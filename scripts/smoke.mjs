import assert from 'node:assert/strict';
const root=process.env.BASE_URL||'http://localhost:8080';
async function request(path,options,status=200){const r=await fetch(root+path,options);assert.equal(r.status,status);return r.json();}
await request('/api/health');
for(const scenario of ['normal','overvoltage','undervoltage','overheating','imbalance','multiple']){const run=await request('/api/simulations',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({scenario})},201);assert.equal(run.telemetry.length,scenario==='normal'?10:5);assert.equal(run.run.final_status,scenario==='normal'?'CONTINUE':'STOP');const saved=await request('/api/simulations/'+run.run.id);assert.deepEqual(saved.telemetry,run.telemetry);assert.deepEqual(saved.faults,run.faults);console.log('PASS',scenario);}
await request('/api/simulations',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({scenario:'bad'})},400);
assert.ok((await request('/api/simulations')).length>=6);
console.log('API and persistence checks passed');
