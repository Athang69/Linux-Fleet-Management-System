CREATE TABLE nodes (
    id              UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    hostname        VARCHAR(253) NOT NULL,
    ip_address      INET NOT NULL,
    ssh_port        INTEGER DEFAULT 22,
    agent_port      INTEGER DEFAULT 9200,
    agent_token     TEXT NOT NULL,
    os_info         JSONB,
    hardware_info   JSONB,
    labels          JSONB DEFAULT '{}',
    status          VARCHAR(32) DEFAULT 'pending',
    last_seen       TIMESTAMPTZ,
    prometheus_job  VARCHAR(128),
    onboarded_by    UUID REFERENCES users(id),
    onboarded_at    TIMESTAMPTZ DEFAULT NOW()
);
CREATE INDEX ON nodes (status);
