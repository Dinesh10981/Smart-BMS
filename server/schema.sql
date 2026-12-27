CREATE TABLE IF NOT EXISTS simulation_runs (id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY, scenario text NOT NULL, created_at timestamptz NOT NULL DEFAULT now(), final_status text NOT NULL);
CREATE TABLE IF NOT EXISTS telemetry (run_id bigint REFERENCES simulation_runs(id) ON DELETE CASCADE, step integer NOT NULL, data jsonb NOT NULL, PRIMARY KEY(run_id,step));
CREATE TABLE IF NOT EXISTS fault_events (id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY, run_id bigint REFERENCES simulation_runs(id) ON DELETE CASCADE, step integer NOT NULL, cell integer, fault_type text NOT NULL);
