# Smart BMS
Smart Battery Management and Fault Detection System — an educational full-stack battery simulation, not a hardware controller.

## Quick start (Mac / Linux / Windows with Docker Desktop)
From this directory, run `docker compose up --build -d`, then open http://localhost:8080. Run normal and multiple scenarios, inspect History, and export CSV. Stop with `docker compose down` (database volume is retained). Do not use `down -v` unless you intend to erase saved runs.

## Architecture
React + HTML5/CSS3 + Recharts -> Express REST API -> native C engine (JSON stdout) -> PostgreSQL. The API persists each run, its telemetry and fault events in one transaction. No shared temporary CSV file is used; each child process returns independent output. The UI exports CSV from the stored run.

## Validation
`make -C engine all test` runs 20 C assertions. `node --test server/engine.test.js` runs seven Node-to-C tests. After Compose starts, `node scripts/smoke.mjs` exercises the API and database. GitHub Actions is configured to run these checks and build the frontend. CI execution is not confirmed until pushed to GitHub.

## Development without Docker
Install Node 22, a C compiler, make and PostgreSQL. Create a database and set DATABASE_URL in the server shell. Run `make -C engine`, `cd server && npm install && npm start`; in another shell run `cd web && npm install && npm run dev`. Vite proxies API requests to localhost:8080. For the production build run `cd web && npm run build` and use the Express port.

## API
GET /api/health; GET /api/simulations (latest 100); POST /api/simulations with JSON {"scenario":"multiple"}; GET /api/simulations/:id. Valid scenarios: normal, overvoltage, undervoltage, overheating, imbalance, multiple.

## Deployment
The Dockerfile builds the frontend and C executable and serves both API and frontend from one port (8080 or PORT). Deploy it to a container hosting service and provide DATABASE_URL for a PostgreSQL instance. Enable TLS at the host. Before public exposure add authentication or access restriction, request rate limits, retention controls and deployment-specific secret management. The current Compose setup is bound to localhost and uses a local demo password. No cloud service has been provisioned. For a private portfolio demo, use access-controlled hosting. Dependencies have version ranges; generate and commit npm lockfiles after installation for reproducibility.

## Model assumptions
8S1P, 2.5 Ah, nominal 29.6 V; deterministic linear voltage and simplified temperature models; 60 simulated seconds per step. Faults injected at step 5; normal run ends at step 10. STOP terminates simulation only. Thresholds are illustrative. No hardware, real-time guarantees, balancing actuation or electrochemical accuracy are claimed.
