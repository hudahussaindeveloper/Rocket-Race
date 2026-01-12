#include "types.h"

/*
  Function: registerRocket()
  Purpose: Adds a rocket to the mission
  input/output: mission - Reference to mission structure
  input: rocket - Reference to rocket to register
  Returns -1 if maximum rocket capacity reached
 */
    
int registerRocket(MissionType *mission, RocketType *rocket){
  if (mission->rocketCount == MAX_ROCKETS) {
    printf("Cannot register additional rockets\n");
    return -1;
  }
  mission->rockets[mission->rocketCount] = rocket;
  mission->rocketCount += 1;
  return 0;
}

/*
  Function: adjustPosition()
  Purpose: Calculates position change for rocket movement
  input/output: position - Reference to integer for position adjustment
*/

void adjustPosition(int *position){
  int random_val = randomNum(10);
  if (random_val < 7){
    random_val = -(randomNum(4) + 1);
  }
  else {
    random_val = randomNum(3) + 1;
  }
  *position = random_val;
  return;
}

/*
  Function: getFuelColumn()
  Purpose: Calculates display column for rocket's fuel indicator
  input: mission - Reference to MissionType
  input: rocket - Reference to RocketType
  input/output: fuel_col - Reference to column value
*/

void getFuelColumn(MissionType *mission, RocketType *rocket, int *fuel_col) {
  int found = FALSE_VAL;
  int column = -2;
  int i = 0;
  while(!found && i < mission->rocketCount) {
    column += 2;
    column += strlen(mission->rockets[i]->entity.symbol);
    if (mission->rockets[i] == rocket) {
      found = TRUE_VAL;
    }
    i++;
  }
  *fuel_col = column;
  return;
}

/*
  Function: updateFuelDisplay()
  Purpose: Updates rocket's fuel display on screen
  input: mission - Reference to MissionType
  input: rocket - Reference to RocketType
  input: fuel_value - Current fuel value to display
*/

void updateFuelDisplay(MissionType *mission, RocketType *rocket, int fuel_value) {
  int fuel_col = 0;
  getFuelColumn(mission, rocket, &fuel_col);
  char fuel_str[20];
  if(fuel_value < 10) {
    sprintf(fuel_str, "0%d", fuel_value);
  }
  else{
    sprintf(fuel_str, "%d", fuel_value);
  }
  displayText(fuel_str, 2, fuel_col + FUEL_COL + 6);
  return;
}

/*
  Function: displayCollisionInfo()
  Purpose: Shows collision status message
  input: rocket - Reference to collided rocket
  input: info_row - Row for status display
  input: info_col - Column for status display
 */

void displayCollisionInfo(RocketType *rocket, int info_row, int info_col){
  char message[MAX_STR + 100];
  strcpy(message, "STATUS: Collision detected - ");
  strcat(message, rocket->callsign);
  strcat(message, " hit by asteroid");
  displayText(message, info_row, info_col);
  return;
}

/*
  Function: displayCrashInfo()
  Purpose: Shows rocket crash status message
  input: rocket - Reference to crashed rocket
  input: info_row - Row for status display
  input: info_col - Column for status display
 */

void displayCrashInfo(RocketType *rocket, int info_row, int info_col) {
  char message[MAX_STR + 100];
  strcpy(message, "STATUS: ");
  strcat(message, rocket->callsign);
  strcat(message, " has crashed");
  displayText(message, info_row, info_col);
  return;
}

void* launchRocket(void* arg){
  RocketType *rocket = ((RocketType *)arg);
  while (rocket->entity.position != STATION_POS && !rocket->crashed) {
    int adjustment;
    int target_pos;
    adjustPosition(&adjustment);
    target_pos = adjustment + rocket->entity.position;
    
    if (target_pos > STATION_POS) {
      target_pos = STATION_POS;
      adjustment = target_pos - rocket->entity.position;
    }
    if (target_pos < LAUNCH_PAD) {
      target_pos = LAUNCH_PAD;
      adjustment = target_pos - rocket->entity.position;
    }
    
    if (adjustment < 0) {
      rocket->fuel += adjustment;
      if (rocket->fuel < 0){
        rocket->fuel = 0;
      }
    }
    
    if (sem_wait(&(mission->lock)) < 0) {
      exit(1);
    }
    
    for (int i = 0; i < mission->asteroidCount; i++){
      if (mission->asteroids[i]->lane == rocket->entity.lane && 
          mission->asteroids[i]->position == target_pos){
        displayCollisionInfo(rocket, mission->infoRow, INFO_COL);
        rocket->fuel -= 3;
        mission->infoRow += 1;
        if (rocket->fuel < 0){
          rocket->fuel = 0;
        }
      }
    }
    
    if (sem_post(&(mission->lock)) < 0) {
      exit(1);
    }
    
    if (rocket->fuel == 0) {
      if (sem_wait(&(mission->lock)) < 0) {
        exit(1);
      }
      displayCrashInfo(rocket, mission->infoRow, INFO_COL);
      mission->infoRow += 1;
      rocket->crashed = TRUE_VAL;
      strcpy(rocket->entity.symbol, "X");
      if (sem_post(&(mission->lock)) < 0) {
        exit(1);
      }
    }
    
    if (sem_wait(&(mission->lock)) < 0) {
      exit(1);
    }
    displayText(" ", rocket->entity.position, rocket->entity.lane);
    displayText(rocket->entity.symbol, target_pos, rocket->entity.lane);
    updateFuelDisplay(mission, rocket, rocket->fuel);
    if (sem_post(&(mission->lock)) < 0) {
      exit(1);
    }
    
    rocket->entity.position += adjustment;
    usleep(250000);
  }
  
  if (rocket->entity.position == STATION_POS && !rocket->crashed && 
      strcmp(mission->firstArrival, "") == 0) {
    strcpy(mission->firstArrival, rocket->callsign);
    if (sem_wait(&(mission->lock)) < 0) {
      exit(1);
    }
    displayText(rocket->entity.symbol, rocket->entity.position, rocket->entity.lane);
    if (sem_post(&(mission->lock)) < 0) {
      exit(1);
    }
  }
  return(0);
}
