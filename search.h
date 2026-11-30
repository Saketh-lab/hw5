/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include <cstddef>
#include <queue>
#include <vector>


#include "mothership.h"
#include "seafloor_survey.h"

// #include "examples/robot_selector.h" // EXAMPLE

class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  static constexpr int EXPLORATION_CHUNK = 2000;
  Mothership &mothership; // REQUIRED

  SeafloorSurvey seafloorSurvey; // OPTIONAL

  // int robotsExplored = 0; // EXAMPLE
  // RobotSelector robotSelector; // EXAMPLE

  // bool isReachable(int robot) const; // EXAMPLE


  struct Candidate{
    int priority;
    int robot;
    int atPosition;
  };

  struct Candidate_less{
    bool operator()(const Candidate &a, const Candidate&b) const{
      if(a.priority != b.priority){
        return a.priority <b.priority;
      }
      if(a.atPosition != b.atPosition){
        return a.atPosition > b.atPosition;
      }
      return a.robot < b.robot;
    }
  };





  int robotCount=0;
  std::vector<int> position;
  std::vector<int> maxReachable;
  std::vector<bool> active;
  std:: vector<std::vector<int>> abyssesByRobot;
  std::vector<std::size_t>abyssCursor;


  std::priority_queue<Candidate, std::vector<Candidate>, Candidate_less> frontier;

  void initializeAbysses();
  void refreshBound(int robot);
  void pushCandidate(int robot);
  void notifyNeighbors(int robot);
};
