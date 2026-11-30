/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  explicit SeafloorSurvey(int roboCount =0);
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  // bool hasDebris() const; // EXAMPLE

private:
int robotCount = 0;
  std::vector<std::vector<int>> debrisbyRobot; // TOY APPROACH

  // int discoveriesRecorded = 0; // EXAMPLE
};
