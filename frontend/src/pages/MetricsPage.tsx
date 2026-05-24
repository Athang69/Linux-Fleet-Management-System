import React, { useEffect, useState } from 'react';
import { GrafanaEmbed } from '../components/common/GrafanaEmbed';
import { fetchPrometheusTargets } from '../api/metrics';
import { StatusBadge } from '../components/common/StatusBadge';

export const MetricsPage: React.FC = () => {
  const [targets, setTargets] = useState<any[]>([]);

  useEffect(() => {
    fetchPrometheusTargets().then(setTargets).catch(console.error);
  }, []);

  return (
    <div className="space-y-6">
      <div className="flex justify-between items-center">
        <h1 className="text-2xl font-bold text-white">Global Metrics</h1>
        <a 
          href="http://localhost:3001" 
          target="_blank" 
          rel="noreferrer"
          className="text-sm font-medium text-accent hover:underline"
        >
          Open Native Grafana ↗
        </a>
      </div>

      <GrafanaEmbed url="http://localhost:3001/d/fleet-overview?kiosk" height="600px" />

      <div className="bg-bgCard border border-gray-800 rounded-lg overflow-hidden mt-8">
        <div className="px-6 py-4 border-b border-gray-800">
          <h2 className="text-lg font-medium text-white">Prometheus Active Scrape Targets</h2>
        </div>
        <div className="overflow-x-auto">
          <table className="min-w-full divide-y divide-gray-800">
            <thead className="bg-gray-900/50">
              <tr>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">Hostname</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">Target (IP:Port)</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">Status</th>
              </tr>
            </thead>
            <tbody className="divide-y divide-gray-800">
              {targets.map((t, i) => (
                <tr key={i} className="hover:bg-gray-800/30">
                  <td className="px-6 py-4 whitespace-nowrap text-sm font-medium text-white">{t.labels?.hostname}</td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-textMuted font-mono">{t.targets?.[0]}</td>
                  <td className="px-6 py-4 whitespace-nowrap"><StatusBadge status="online" /></td>
                </tr>
              ))}
              {targets.length === 0 && (
                <tr>
                  <td colSpan={3} className="px-6 py-8 text-center text-textMuted text-sm">No targets configured.</td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      </div>
    </div>
  );
};
