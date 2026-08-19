#pragma once

// Process current GPS data and update navigation logic
void processNavigation();
void handleWaypointButtons();
int getCurrentWaypoint();
int getTotalWaypoints();
void setCurrentWaypoint(int index);