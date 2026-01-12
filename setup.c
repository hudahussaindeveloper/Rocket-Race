#include "types.h"

/*
  Function: setupRocket()
  Purpose: Initializes a rocket with specified parameters
  input/output: rocket - Reference to RocketType to initialize
  input: callsign - string for rocket identifier
  input: symbol - string for display character
  input: lane - integer for rocket's travel lane
  input: max_fuel - integer for starting fuel
  input: start_pos - integer for initial position
  Returns -1 if callsign or symbol exceeds maximum length
 */

int setupRocket(RocketType *rocket, char* callsign, char* symbol, int lane, int max_fuel, int start_pos) {
  if (strlen(callsign) > MAX_STR || strlen(symbol) > MAX_STR) {
    printf("Callsign or symbol exceeds maximum length\n");
    return -1;
  }
  strcpy(rocket->callsign, callsign);
  (rocket->entity).lane = lane;
  strcpy((rocket->entity).symbol, symbol);
  (rocket->entity).position = start_pos;
  rocket->fuel = max_fuel;
  rocket->crashed = FALSE_VAL;
  return 0;
}

/*
  Function: setupMission()
  Purpose: Initializes mission structure with default values and semaphore
  input: info_row - integer for status display row
  Exits if semaphore initialization fails
 */

void setupMission(MissionType *mission, int info_row){
  mission->rocketCount = 0;
  mission->asteroidCount = 0;
  strcpy(mission->firstArrival, "");
  if (sem_init(&(mission->lock), 0, 1) < 0) {
    printf("Semaphore initialization failed\n");
    exit(1);
  }
  mission->infoRow = info_row;
  return;
}

/*
  Function: setupAsteroid()
  Purpose: Initializes an asteroid entity
  input/output: asteroid - Reference to EntityType to initialize
  input: start_pos - integer for spawn position
 */
  
void setupAsteroid(EntityType *asteroid, int start_pos){
  strcpy(asteroid->symbol, "*");
  asteroid->position = start_pos;
  return;
}

/*
  Function: cleanupMission
  Purpose: Frees dynamically allocated memory for rockets and asteroids
  input/output: mission - Reference to mission structure
*/

void cleanupMission(MissionType *mission){
  for(int i = 0; i < mission->rocketCount; i++){
    free(mission->rockets[i]);
  }
  for(int i = 0; i < mission->asteroidCount; i++){
    free(mission->asteroids[i]);
  }
  return;
}

/*
  Function: initializeFuelDisplay()
  Purpose: Displays fuel indicator for all rockets
  input: mission - Reference to mission structure
  input: max_fuel - maximum fuel value
*/

void initializeFuelDisplay(MissionType *mission, int max_fuel) {
  char header[9 + ((MAX_STR+1) * mission->rocketCount)];
  strcpy(header, "");
  strcat(header, "Fuel: ");
  for (int i = 0; i < mission->rocketCount; i++){
    strcat(header, mission->rockets[i]->entity.symbol);
    strcat(header, "  ");
  }
  displayText(header, FUEL_ROW, FUEL_COL);
  for (int i = 0; i < mission->rocketCount; i++) {
    updateFuelDisplay(mission, mission->rockets[i], MAX_FUEL);
  }
  return;
}
