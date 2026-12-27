import {execFile} from 'node:child_process';
import {promisify} from 'node:util';
import {fileURLToPath} from 'node:url';
export const scenarios=['normal','overvoltage','undervoltage','overheating','imbalance','multiple'];
const execute=promisify(execFile);
const executable=fileURLToPath(new URL('../engine/bms',import.meta.url));
export async function simulate(scenario){if(!scenarios.includes(scenario))throw new Error('Invalid scenario');const {stdout}=await execute(executable,[scenario],{timeout:10000,maxBuffer:1024*1024});return JSON.parse(stdout);}
export function faults(rows){return rows.flatMap(row=>[...row.cells.flatMap(c=>['overvoltage','undervoltage','overheating'].filter(f=>c[f]).map(f=>({step:row.step,cell:c.cell,fault_type:f}))),...(row.imbalance_fault?[{step:row.step,cell:null,fault_type:'imbalance'}]:[])]);}
