/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"
#include <algorithm>
SeafloorSurvey::SeafloorSurvey(int robotCount): robotCount(robotCount), debrisByRobot(robotCount){}

void SeafloorSurvey::recordDebris(Location location){
  if(location.robot < 0 || location.robot>= robotCount){
    return;
  }
  debrisByRobot[location.robot].push_back(location.segment);
}

int SeafloorSurvey::getSignalStrength(Location location) const{
  if(robotCount <= 0){
    return 0;
  }

  const int low = location.segment - SIGNAL_RANGE;
  const int high = location.segment + SIGNAL_RANGE;

  int neighbors[3];
  int count = 0;
  neighbors[count ++]= location.robot;


  const int left = (location.robot -1 + robotCount)% robotCount;
  const int right = (location.robot +1) % robotCount;
  if(left != location.robot){
    neighbors[count++] = left;
  }
  if(right != location.robot && right != left){
    neighbors[count++] = right;
  }
  int strength =0;
  for(int i = 0; i<count; ++i){
    const std::vector<int> &segments = debrisByRobot[neighbors[i]];
    auto itLo = std;;lower_bound(segments.begin(), segments.end(), low);
    auto itHi = std::upper_bound(segments.begin(), segments.end(), high);
    strength += static_cast<int>(itHi - itLo);
  }
  return strength;
}