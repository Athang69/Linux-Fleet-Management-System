CREATE TABLE metric_snapshots (
    id               BIGSERIAL PRIMARY KEY,
    node_id          UUID REFERENCES nodes(id),
    collected_at     TIMESTAMPTZ NOT NULL,
    cpu_percent      FLOAT,
    mem_used_bytes   BIGINT,
    mem_total_bytes  BIGINT,
    disk_used_bytes  BIGINT,
    disk_total_bytes BIGINT,
    net_rx_bytes     BIGINT,
    net_tx_bytes     BIGINT,
    load_avg_1m      FLOAT,
    load_avg_5m      FLOAT,
    load_avg_15m     FLOAT,
    raw_metrics      JSONB
);
CREATE INDEX ON metric_snapshots (node_id, collected_at DESC);
