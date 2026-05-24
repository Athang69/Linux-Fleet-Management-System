import React, { useEffect, useState } from 'react';
import { useMetrics } from '../hooks/useMetrics';
import { fetchNodes } from '../api/nodes';
import { fetchAuditLogs } from '../api/metrics';
import { useDispatch, useSelector } from 'react-redux';
import { setNodes, Node } from '../store/nodesSlice';
import { RootState } from '../store';
import { Server, Activity, ShieldAlert, Cpu } from 'lucide-react';
import { StatusBadge } from '../components/common/StatusBadge';
import { LineChart, Line, ResponsiveContainer, YAxis } from 'recharts';
import { Link } from 'react-router-dom';

const StatCard = ({ title, value, icon: Icon, colorClass }: any) => (
  <div className="bg-bgCard border border-gray-800 rounded-lg p-6 flex items-center">
    <div className={`p-4 rounded-full mr-4 ${colorClass}`}>
      <Icon className="h-6 w-6 text-white" />
    </div>
    <div>
      <p className="text-sm font-medium text-textMuted">{title}</p>
      <p className="text-2xl font-bold text-white">{value}</p>
    </div>
  </div>
);

export const DashboardPage: React.FC = () => {
  const { summary, fleetHistory, loadSummary, loadHistory } = useMetrics();
  const dispatch = useDispatch();
  const nodes = useSelector((state: RootState) => state.nodes.nodes);
  const [logs, setLogs] = useState<any[]>([]);

  useEffect(() => {
    loadSummary();
    loadHistory();
    fetchNodes().then(data => dispatch(setNodes(data)));
    fetchAuditLogs().then(data => setLogs(data.slice(0, 20)));

    const interval = setInterval(() => {
      loadSummary();
      fetchNodes().then(data => dispatch(setNodes(data)));
      fetchAuditLogs().then(data => setLogs(data.slice(0, 20)));
    }, 30000);
    return () => clearInterval(interval);
  }, [loadSummary, loadHistory, dispatch]);

  return (
    <div className="space-y-6">
      <h1 className="text-2xl font-bold text-white">Fleet Overview</h1>
      
      <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-6">
        <StatCard title="Total Nodes" value={summary?.total_nodes || 0} icon={Server} colorClass="bg-blue-600/80" />
        <StatCard title="Online" value={summary?.online_count || 0} icon={Activity} colorClass="bg-green-600/80" />
        <StatCard title="Offline" value={summary?.offline_count || 0} icon={ShieldAlert} colorClass="bg-red-600/80" />
        <StatCard title="Avg CPU %" value={`${(summary?.avg_cpu_percent || 0).toFixed(1)}%`} icon={Cpu} colorClass="bg-purple-600/80" />
      </div>

      <div className="grid grid-cols-1 lg:grid-cols-3 gap-6">
        <div className="bg-bgCard border border-gray-800 rounded-lg p-6 lg:col-span-2">
          <h2 className="text-lg font-medium text-white mb-4">Fleet CPU Trend (24h)</h2>
          <div className="h-48 w-full">
            <ResponsiveContainer width="100%" height="100%">
              <LineChart data={fleetHistory}>
                <YAxis hide domain={[0, 100]} />
                <Line type="monotone" dataKey="cpu" stroke="#4a9eff" strokeWidth={2} dot={false} isAnimationActive={false} />
              </LineChart>
            </ResponsiveContainer>
          </div>
        </div>

        <div className="bg-bgCard border border-gray-800 rounded-lg p-6">
          <h2 className="text-lg font-medium text-white mb-4">Recent Audit Logs</h2>
          <div className="space-y-4 max-h-48 overflow-y-auto pr-2 custom-scrollbar">
            {logs.map((log) => (
              <div key={log.id} className="text-sm border-b border-gray-800/50 pb-2 last:border-0">
                <p className="text-white font-medium">{log.action}</p>
                <p className="text-textMuted text-xs flex justify-between mt-1">
                  <span>{log.user} on {log.node}</span>
                  <span>{new Date(log.timestamp).toLocaleTimeString()}</span>
                </p>
              </div>
            ))}
          </div>
        </div>
      </div>

      <div className="bg-bgCard border border-gray-800 rounded-lg overflow-hidden">
        <div className="px-6 py-4 border-b border-gray-800">
          <h2 className="text-lg font-medium text-white">Node Status</h2>
        </div>
        <div className="overflow-x-auto">
          <table className="min-w-full divide-y divide-gray-800">
            <thead className="bg-gray-900/50">
              <tr>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase tracking-wider">Hostname</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase tracking-wider">IP Address</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase tracking-wider">Status</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase tracking-wider">CPU %</th>
                <th className="px-6 py-3 text-left text-xs font-medium text-textMuted uppercase tracking-wider">Last Seen</th>
              </tr>
            </thead>
            <tbody className="divide-y divide-gray-800">
              {nodes.map((node: Node) => (
                <tr key={node.id} className="hover:bg-gray-800/30 transition-colors">
                  <td className="px-6 py-4 whitespace-nowrap">
                    <Link to={`/nodes/${node.id}`} className="text-accent hover:underline font-medium">
                      {node.hostname}
                    </Link>
                  </td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-textMuted">{node.ip_address}</td>
                  <td className="px-6 py-4 whitespace-nowrap"><StatusBadge status={node.status} /></td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-white">{node.cpu_percent.toFixed(1)}%</td>
                  <td className="px-6 py-4 whitespace-nowrap text-sm text-textMuted">
                    {node.last_seen ? new Date(node.last_seen).toLocaleString() : 'Never'}
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      </div>
    </div>
  );
};
