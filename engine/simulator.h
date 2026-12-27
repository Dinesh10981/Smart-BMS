#ifndef SIMULATOR_H
#define SIMULATOR_H
#include "bms.h"
typedef enum {SCENARIO_NORMAL,SCENARIO_OVERVOLTAGE,SCENARIO_UNDERVOLTAGE,SCENARIO_OVERHEATING,SCENARIO_IMBALANCE,SCENARIO_MULTIPLE} Scenario;
void initialize_pack(BatteryPack *p);
void update_sensors(BatteryPack *p,int step,double dt);
void inject_fault(BatteryPack *p,Scenario s);
#endif
