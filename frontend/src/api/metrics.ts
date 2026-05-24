import client from './client';

export const fetchFleetSummary = async () => {
  const { data } = await client.get('/api/v1/metrics/fleet/summary');
  return data;
};

export const fetchFleetHistory = async () => {
  const { data } = await client.get('/api/v1/metrics/fleet/history');
  return data;
};

export const fetchPrometheusTargets = async () => {
  const { data } = await client.get('/api/v1/metrics/prometheus/targets');
  return data;
};

export const fetchAuditLogs = async () => {
  const { data } = await client.get('/api/v1/audit');
  return data;
};
