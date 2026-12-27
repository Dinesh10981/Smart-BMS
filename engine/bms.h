#ifndef BMS_H
#define BMS_H
#include <stdbool.h>
#define NUM_CELLS 8
#define MAX_VOLTAGE_MV 4200
#define MIN_VOLTAGE_MV 3000
#define MAX_IMBALANCE_MV 50
#define MAX_TEMP 60.0
#define CAPACITY_AH 2.5
typedef struct { int voltage_mv; double temperature; } BatteryCell;
typedef struct { BatteryCell cells[NUM_CELLS]; double current,soc; } BatteryPack;
typedef struct { bool overvoltage,undervoltage,overheating; } CellFault;
typedef struct { CellFault cells[NUM_CELLS]; bool imbalance,any_fault; } FaultReport;
double calculate_pack_voltage(const BatteryPack *p);
int calculate_imbalance(const BatteryPack *p);
FaultReport detect_faults(const BatteryPack *p);
double calculate_soc(double old,double current,double dt);
#endif
