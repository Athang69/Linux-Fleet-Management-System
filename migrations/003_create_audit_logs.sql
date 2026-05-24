CREATE TABLE audit_logs (
    id         BIGSERIAL PRIMARY KEY,
    user_id    UUID REFERENCES users(id),
    node_id    UUID REFERENCES nodes(id),
    action     VARCHAR(128) NOT NULL,
    details    JSONB,
    ip_address INET,
    created_at TIMESTAMPTZ DEFAULT NOW()
);
CREATE INDEX ON audit_logs (node_id, created_at DESC);
CREATE INDEX ON audit_logs (user_id, created_at DESC);
