import React, { useEffect, useState } from 'react';
import { fetchAuditLogs } from '../api/metrics';

export const AuditPage: React.FC = () => {
  const [logs, setLogs] = useState<any[]>([]);

  useEffect(() => {
    fetchAuditLogs().then(setLogs).catch(console.error);
  }, []);

  return (
    <div className="space-y-6">
      <h1 className="text-2xl font-bold text-white">Audit Logs</h1>
      
      <div className="bg-bgCard border border-gray-800 rounded-lg overflow-hidden">
        <div className="overflow-x-auto">
          <table className="min-w-full divide-y divide-gray-800">
            <thead className="bg-gray-900/50">
              <tr>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">Time</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">User</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">Node</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">Action</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">IP</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase">Details</th>
              </tr>
            </thead>
            <tbody className="divide-y divide-gray-800">
              {logs.map((log) => (
                <tr key={log.id} className="hover:bg-gray-800/30">
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-textMuted">
                    {new Date(log.timestamp).toLocaleString()}
                  </td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm font-medium text-white">{log.user}</td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-accent">{log.node}</td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-white">
                    <span className="px-2 py-1 rounded bg-gray-800 border border-gray-700 font-mono text-xs">
                      {log.action}
                    </span>
                  </td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-textMuted font-mono">{log.ip_address}</td>
                  <td className="px-6 py-4 text-sm text-textMuted max-w-xs truncate" title={JSON.stringify(log.details)}>
                    {JSON.stringify(log.details)}
                  </td>
                </tr>
              ))}
              {logs.length === 0 && (
                <tr>
                  <td colSpan={6} className="px-6 py-8 text-center text-textMuted">No audit logs found.</td>
                </tr>
              )}
            </tbody>
          </table>
        </div>
      </div>
    </div>
  );
};
