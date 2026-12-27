#include "bms.h"
double calculate_pack_voltage(const BatteryPack *p){int sum=0;for(int i=0;i<NUM_CELLS;i++)sum+=p->cells[i].voltage_mv;return sum/1000.0;}
int calculate_imbalance(const BatteryPack *p){int lo=p->cells[0].voltage_mv,hi=lo;for(int i=1;i<NUM_CELLS;i++){int v=p->cells[i].voltage_mv;if(v<lo)lo=v;if(v>hi)hi=v;}return hi-lo;}
FaultReport detect_faults(const BatteryPack *p){FaultReport r={0};for(int i=0;i<NUM_CELLS;i++){BatteryCell c=p->cells[i];r.cells[i]=(CellFault){c.voltage_mv>MAX_VOLTAGE_MV,c.voltage_mv<MIN_VOLTAGE_MV,c.temperature>MAX_TEMP};r.any_fault |= r.cells[i].overvoltage||r.cells[i].undervoltage||r.cells[i].overheating;}r.imbalance=calculate_imbalance(p)>MAX_IMBALANCE_MV;r.any_fault|=r.imbalance;return r;}
double calculate_soc(double old,double current,double dt){double s=old-current*dt/(CAPACITY_AH*3600)*100;return s<0?0:s>100?100:s;}
