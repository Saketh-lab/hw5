/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>

Search::Search(Mothership &mothership)
    : mothership(mothership),
      seafloorSurvey(mothership.getRobotCount())
{
}

void Search::initializeAbysses()
{
  abyssesByRobot.assign(robotCount, {});
  for (const Location &abyss : mothership.getAbysses())
  {
    if (abyss.robot >=0 && abyss.robot< robotCount)
    {
      abyssesByRobot[abyss.robot].push_back(abyss.segment);
    }
  }
  for (std::vector<int> &segments : abyssesByRobot)
  {
    std::sort(segments.begin(),  segments.end());
  }
}

void Search::refreshBound(int robot)
{
  std::vector<int> &segments = abyssesByRobot[ robot];
  std::size_t &cursor = abyssCursor[robot];

  while (cursor < segments.size() && segments[cursor] <= position[robot])
  {
    ++cursor;
  }

  int boundary = (cursor < segments.size()) ? (segments[cursor] -1) : TETHER_LENGTH;
  maxReachable[robot] = std::min(TETHER_LENGTH, boundary);

  if (maxReachable[robot] <= position[robot])
  {
    active[robot] =false;
  }
}

void Search::pushCandidate(int robot)
{
  if (!active[robot])
  {
    return;
  }
  int signal = seafloorSurvey.getSignalStrength(Location{robot, position[robot]});
  frontier.push(Candidate{signal, robot, position[robot]});
}

void Search::notifyNeighbors(int robot)
{
  if (robotCount<= 1)
  {
    return;
  }
  int left = (robot - 1 + robotCount) % robotCount;
  int right = (robot + 1) % robotCount;

  if (active[left])
  {
    pushCandidate(left);
  }
  if (right != left && active[right])
  {
    pushCandidate(right);
  }
}

SearchResult Search::findShipwreck()
{
  robotCount = mothership.getRobotCount();
  if (robotCount <=0)
  {
    return SearchResult{false, Location{}};
  }

  position.assign(robotCount, 0);
  for (int r = 0; r < robotCount;  ++r)
  {
    position[r] = mothership.getRobotPosition(r);
  }

  maxReachable.assign(robotCount, TETHER_LENGTH);
  active.assign(robotCount, true);
  abyssCursor.assign(robotCount,  0);

  initializeAbysses();

  frontier = std::priority_queue<Candidate, std::vector<Candidate>, Candidate_less>();

  for (int r = 0; r <robotCount; ++r)
  {
    refreshBound(r);
    pushCandidate(r);
  }

  while (!frontier.empty())
  {
    Candidate top = frontier.top();
    frontier.pop();

    int r = top.robot;
    if (!active[r] || position[r] != top.atPosition)
    {
      continue; 
    }

    int freshSignal = seafloorSurvey.getSignalStrength(Location{r, position[r]});
    if (freshSignal != top.priority)
    {
      
      frontier.push(Candidate{freshSignal, r, position[r]});
      continue;
    }

    if (mothership.getActiveRobot()  != r)
    {
      mothership.switchToRobot(r);
    }

    int chunkRemaining = EXPLORATION_CHUNK;
    bool foundDebrisThisChunk = false;

    while (chunkRemaining >0 && active[r])
    {
      int remainingToBoundary = maxReachable[r] - position[r];
      if (remainingToBoundary <=0)
      {
        active[r] = false;
        break;
      }

      int driveAmount = std::min({MAX_SEGMENTS_PER_DRIVE, remainingToBoundary, chunkRemaining});
      DriveResult result = mothership.driveActiveRobot(driveAmount);
      position[r] += result.segmentsMoved;
      chunkRemaining -=  result.segmentsMoved;

      if (result.reason == DriveStopReason::ShipwreckFound)
      {
        return SearchResult{true, Location{r, position[r]}};
      }

      if (result.reason == DriveStopReason::DebrisFound)
      {
        seafloorSurvey.recordDebris(Location{r, position[r]});
        foundDebrisThisChunk = true;
        refreshBound(r);
        break; 
      }

      refreshBound(r);
    }

    if (active[r])
    {
      pushCandidate(r);
    }
    if (foundDebrisThisChunk)
    {
      notifyNeighbors(r);
    }
  }

  return SearchResult{false, Location{}};
}