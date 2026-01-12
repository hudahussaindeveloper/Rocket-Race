#include "types.h"

/*
  Function: setAsteroidLane()
  Purpose: Randomly assigns an asteroid to a lane with equal probability
  input/output: asteroid - Reference to EntityType to set lane for
 */
 
void setAsteroidLane(EntityType *asteroid){
  int random_val = randomNum(3);
  if (random_val == 0) {
    asteroid->lane = (LANE_A + LANE_B) / 2;
  }
  else if (random_val == 1) {
    asteroid->lane = LANE_A;
  }
  else {
    asteroid->lane = LANE_B;
  }
  return;
}

/*
  Function: registerAsteroid()
  Purpose: Adds an asteroid to the mission
  input/output: mission - Reference to mission structure
  input: asteroid - Reference to asteroid to register
*/
 
void registerAsteroid(MissionType *mission, EntityType *asteroid){
  mission->asteroids[mission->asteroidCount] = asteroid;
  mission->asteroidCount += 1;
  return;
}

/*
  Function: terminateAsteroids()
  Purpose: Cancels all asteroid threads
  input/output: mission - Reference to mission structure
*/
 
void terminateAsteroids(MissionType *mission){
  for(int i = 0; i < mission->asteroidCount; i++){
    pthread_cancel(mission->asteroids[i]->thread);
  }
  return;
}
 
/*
  Function: calculateDrift()
  Purpose: Determines how far an asteroid drifts vertically
  input/output: drift - Reference to integer for drift amount
*/

void calculateDrift(int *drift){
  int random_val = randomNum(5) + 1;
  *drift = random_val;
  return;
}

/*
  Function: calculateLaneShift()
  Purpose: Determines horizontal lane shift for asteroid
  input/output: shift - Reference to integer for lane shift
*/
 
void calculateLaneShift(int *shift){
  int random_val = randomNum(3);
  if (random_val == 0){
    *shift = 0;
  }
  else if (random_val == 1) {
    *shift = -2;
  }
  else {
    *shift = 2;
  }
  return;
}

/*
  Function: asteroidMovement()
  Purpose: Updates asteroid position based on rocket positions
  input: mission - Reference to MissionType
  input/output: asteroid - Reference to asteroid EntityType
  input/output: lane_shift - Reference to calculated lane shift value
*/

void asteroidMovement(MissionType *mission, EntityType *asteroid, int *lane_shift) {
  calculateLaneShift(lane_shift);
  int nearest_lane = mission->rockets[0]->entity.lane;
  int previous = mission->rockets[0]->entity.lane;
  int valid_lane = FALSE_VAL;
  int target_lane = asteroid->lane + *lane_shift;
    
  for (int i = 0; i < mission->rocketCount; i++){
    if (target_lane == mission->rockets[i]->entity.lane){
      valid_lane = TRUE_VAL;
    }
    if (abs(target_lane - mission->rockets[i]->entity.lane) < abs(target_lane - nearest_lane)){ 
      nearest_lane = mission->rockets[i]->entity.lane;
    }
    if (target_lane == (mission->rockets[i]->entity.lane + previous) / 2){
      valid_lane = TRUE_VAL;
    }
    if (abs(target_lane - ((mission->rockets[i]->entity.lane + previous) / 2)) < abs(target_lane - nearest_lane)){
      nearest_lane = mission->rockets[i]->entity.lane + previous / 2;
    }
    previous = mission->rockets[i]->entity.lane;
  }
  
  if (!valid_lane){
    *lane_shift = nearest_lane - asteroid->lane;
  }
  return;
}

void* spawnAsteroid(void* arg){
  EntityType *asteroid = ((EntityType *)arg);
  while (asteroid->position > LAUNCH_PAD) {
    int drift_amount;
    int lane_shift = 0;
    calculateDrift(&drift_amount);
    
    if (asteroid->position - drift_amount < LAUNCH_PAD){
      drift_amount = abs(asteroid->position - LAUNCH_PAD);
    }
    asteroidMovement(mission, asteroid, &lane_shift);
    
    if (sem_wait(&(mission->lock)) < 0) {
      exit(1);
    }
    displayText(" ", asteroid->position, asteroid->lane);
    displayText(asteroid->symbol, asteroid->position - drift_amount, asteroid->lane + lane_shift);
    if (sem_post(&(mission->lock)) < 0) {
      exit(1);
    }
    
    asteroid->position -= drift_amount;
    asteroid->lane += lane_shift;
    usleep(700000);
  }
  return(0);
}
