#include "simulator.h"
void initialize_pack(BatteryPack *p){p->soc=100;p->current=0;for(int i=0;i<NUM_CELLS;i++)p->cells[i]=(BatteryCell){4200,25};}
void update_sensors(BatteryPack *p,int step,double dt){p->current=1+(step%5)*.25;p->soc=calculate_soc(p->soc,p->current,dt);for(int i=0;i<NUM_CELLS;i++)p->cells[i]=(BatteryCell){3000+(int)(p->soc*12)-(i%3)*5,25+p->current*2+(i%3)*.5};}
void inject_fault(BatteryPack *p,Scenario s){if(s==SCENARIO_OVERVOLTAGE||s==SCENARIO_MULTIPLE)p->cells[4].voltage_mv=4500;if(s==SCENARIO_UNDERVOLTAGE||s==SCENARIO_MULTIPLE)p->cells[6].voltage_mv=2800;if(s==SCENARIO_OVERHEATING||s==SCENARIO_MULTIPLE)p->cells[5].temperature=75;if(s==SCENARIO_IMBALANCE)p->cells[2].voltage_mv=p->cells[0].voltage_mv-100;}
