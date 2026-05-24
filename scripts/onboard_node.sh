#!/bin/bash
# Usage: curl -fsSL http://<manager>/onboard.sh | \
#        AGENT_TOKEN=<token> MANAGER_URL=<url> bash
set -euo pipefail

AGENT_TOKEN="${AGENT_TOKEN:?AGENT_TOKEN is required}"
MANAGER_URL="${MANAGER_URL:?MANAGER_URL is required}"
AGENT_PORT="${AGENT_PORT:-9200}"
INSTALL_DIR="/usr/local/bin"
CONFIG_DIR="/etc/fleet-agent"

echo "[fleet-agent] Downloading agent binary..."
curl -fsSL "${MANAGER_URL}/downloads/fleet-agent" -o /tmp/fleet-agent
chmod +x /tmp/fleet-agent
mv /tmp/fleet-agent "${INSTALL_DIR}/fleet-agent"

echo "[fleet-agent] Writing config..."
mkdir -p "${CONFIG_DIR}"
cat > "${CONFIG_DIR}/config.json" <<EOF
{
  "manager_url": "${MANAGER_URL}",
  "agent_token": "${AGENT_TOKEN}",
  "agent_port": ${AGENT_PORT},
  "collect_interval_seconds": 15,
  "heartbeat_interval_seconds": 30
}
EOF

echo "[fleet-agent] Installing systemd service..."
cat > /etc/systemd/system/fleet-agent.service <<EOF
[Unit]
Description=Fleet Manager Agent
After=network.target

[Service]
ExecStart=${INSTALL_DIR}/fleet-agent
Restart=always
RestartSec=5
EnvironmentFile=-/etc/fleet-agent/env

[Install]
WantedBy=multi-user.target
EOF

systemctl daemon-reload
systemctl enable --now fleet-agent
echo "[fleet-agent] Agent installed and running on port ${AGENT_PORT}"
