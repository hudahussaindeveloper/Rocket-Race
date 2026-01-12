#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <curses.h>

#define LAUNCH_PAD     2
#define STATION_POS   35
#define LANE_A        10
#define LANE_B        14
#define MAX_FUEL      50
#define MAX_ROCKETS   20
#define MAX_ASTEROIDS 50
#define MAX_STR       16
#define MAX_BUF       80

#define FUEL_ROW      0
#define FUEL_COL     30
#define INFO_ROW      4
#define INFO_COL     30

#define TRUE_VAL      1
#define FALSE_VAL     0

#define ASTEROID_SPAWN_RATE  3

typedef struct {
  pthread_t thread;
  char symbol[MAX_STR];
  int  position;
  int  lane;
} EntityType;

typedef struct {
  EntityType entity;
  char callsign[MAX_STR];
  int  fuel;
  int  crashed;
} RocketType;

typedef struct {
  int rocketCount;
  RocketType *rockets[MAX_ROCKETS];
  int asteroidCount;
  EntityType *asteroids[MAX_ASTEROIDS];
  char firstArrival[MAX_STR];
  int  infoRow;
  sem_t lock;
} MissionType;

void initDisplay();
void cleanupDisplay(int);
void displayText(char*, int, int);
int  randomNum(int);

void *launchRocket(void*);
void *spawnAsteroid(void*);

extern MissionType *mission;

int setupRocket(RocketType *rocket, char* callsign, char* symbol, int lane, int max_fuel, int start_pos);
void setupMission(MissionType *mission, int info_row);
int registerRocket(MissionType *mission, RocketType *rocket);
void setupAsteroid(EntityType *asteroid, int start_pos);
void setAsteroidLane(EntityType *asteroid);
void registerAsteroid(MissionType *mission, EntityType *asteroid);
void terminateAsteroids(MissionType *mission);
void cleanupMission(MissionType *mission);
void calculateLaneShift(int *shift);
void calculateDrift(int *drift);
void adjustPosition(int *position);
void initializeFuelDisplay(MissionType *mission, int max_fuel);
void getFuelColumn(MissionType *mission, RocketType *rocket, int *fuel_col);
void updateFuelDisplay(MissionType *mission, RocketType *rocket, int fuel_value);
void displayCollisionInfo(RocketType *rocket, int info_row, int info_col);
void displayCrashInfo(RocketType *rocket, int info_row, int info_col);
void asteroidMovement(MissionType *mission, EntityType *asteroid, int *lane_shift);
