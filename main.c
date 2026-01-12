#include "types.h"
#include <stdio.h>
#include <stdlib.h>

MissionType *mission;

int main(){
  mission = malloc(sizeof(MissionType));
  RocketType *apollo = malloc(sizeof(RocketType));
  RocketType *falcon = malloc(sizeof(RocketType));
  setupRocket(apollo, "Apollo", "A", LANE_A, MAX_FUEL, LAUNCH_PAD);
  setupRocket(falcon, "Falcon", "F", LANE_B, MAX_FUEL, LAUNCH_PAD);
  setupMission(mission, INFO_ROW);
  srand((unsigned)time(NULL));
  initDisplay();
  registerRocket(mission, apollo);
  registerRocket(mission, falcon);
  initializeFuelDisplay(mission, MAX_FUEL);
  
  for (int i = 0; i < mission->rocketCount; i++) {
    pthread_t r;
    pthread_create(&r, NULL, launchRocket, mission->rockets[i]);
    mission->rockets[i]->entity.thread = r;
  }
  
  int all_crashed = FALSE_VAL;
  while(strcmp(mission->firstArrival, "") == 0 && !all_crashed){
    int random_val = randomNum(10);
    if (random_val < ASTEROID_SPAWN_RATE){
      EntityType *asteroid = malloc(sizeof(EntityType));
      setupAsteroid(asteroid, STATION_POS);
      setAsteroidLane(asteroid);
      pthread_t at;
      pthread_create(&at, NULL, spawnAsteroid, asteroid);
      asteroid->thread = at;
      registerAsteroid(mission, asteroid);
    }
    all_crashed = TRUE_VAL;
    for(int i = 0; i < mission->rocketCount; i++){
      if(mission->rockets[i]->crashed == FALSE_VAL){
        all_crashed = FALSE_VAL;
      }
    }
    usleep(250000);
  }
  
  for (int i = 0; i < mission->rocketCount; i++) {
    pthread_join(mission->rockets[i]->entity.thread, NULL);
  }
  terminateAsteroids(mission);
  
  if (all_crashed){
    displayText("RESULT: Mission failed - all rockets lost", mission->infoRow, INFO_COL);
  }
  else {
    char result[30 + MAX_STR] = "RESULT: First to dock: ";
    strcat(result, mission->firstArrival);
    displayText(result, mission->infoRow, INFO_COL);
  }
  
  cleanupDisplay(LAUNCH_PAD + 5);
  cleanupMission(mission);
  free(mission);
  return 0;
}
