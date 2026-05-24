import { useEffect, useState } from 'react';
import { useParams } from 'react-router-dom';
import { fetchNode } from '../api/nodes';
import { StatusBadge } from '../components/common/StatusBadge';
import { GrafanaEmbed } from '../components/common/GrafanaEmbed';
import { CpuChart } from '../components/metrics/CpuChart';
import { MemoryChart } from '../components/metrics/MemoryChart';
import { NetworkChart } from '../components/metrics/NetworkChart';
import { CommandTerminal } from '../components/commands/CommandTerminal';
import { useWebSocket } from '../hooks/useWebSocket';

export const NodeDetailPage: React.FC = () => {
  const { id } = useParams<{ id: string }>();
  const [node, setNode] = useState<any>(null);
  const [activeTab, setActiveTab] = useState('metrics');
  const { sendMessage } = useWebSocket();

  useEffect(() => {
    if (!id) return;
    fetchNode(id).then(setNode);
    sendMessage({ subscribe: id });
    return () => sendMessage({ unsubscribe: true });
  }, [id, sendMessage]);

  if (!node) return <div className="p-8 text-center text-textMuted">Loading node details...</div>;

  return (
    <div className="space-y-6">
      <div className="bg-bgCard border border-gray-800 rounded-lg p-6">
        <div className="flex justify-between items-start">
          <div>
            <h1 className="text-2xl font-bold text-white mb-2">{node.hostname}</h1>
            <div className="flex gap-4 text-sm text-textMuted">
              <span>{node.ip_address}</span>
              <span>•</span>
              <span>{node.os_info?.distro || 'Unknown OS'}</span>
              <span>•</span>
              <span>{node.hardware_info?.arch || 'Unknown Arch'}</span>
            </div>
          </div>
          <div className="text-right">
            <StatusBadge status={node.status} />
            <p className="text-xs text-textMuted mt-2">
              Last seen: {node.last_seen ? new Date(node.last_seen).toLocaleString() : 'Never'}
            </p>
          </div>
        </div>
      </div>

      <div className="border-b border-gray-800">
        <nav className="-mb-px flex space-x-8">
          {['metrics', 'terminal', 'grafana'].map((tab) => (
            <button
              key={tab}
              onClick={() => setActiveTab(tab)}
              className={`whitespace-nowrap py-4 px-1 border-b-2 font-medium text-sm capitalize ${
                activeTab === tab
                  ? 'border-accent text-accent'
                  : 'border-transparent text-textMuted hover:text-white hover:border-gray-300'
              }`}
            >
              {tab}
            </button>
          ))}
        </nav>
      </div>

      <div className="mt-6">
        {activeTab === 'metrics' && (
          <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
            <div className="bg-bgCard border border-gray-800 rounded-lg p-4">
              <h3 className="text-white font-medium mb-4">CPU Usage</h3>
              <CpuChart data={[...(node.metrics || [])].reverse()} />
            </div>
            <div className="bg-bgCard border border-gray-800 rounded-lg p-4">
              <h3 className="text-white font-medium mb-4">Memory Usage</h3>
              <MemoryChart data={[...(node.metrics || [])].reverse()} />
            </div>
            <div className="bg-bgCard border border-gray-800 rounded-lg p-4 lg:col-span-2">
              <h3 className="text-white font-medium mb-4">Network Traffic</h3>
              <NetworkChart data={[...(node.metrics || [])].reverse()} />
            </div>
          </div>
        )}

        {activeTab === 'terminal' && (
          <CommandTerminal nodeId={id!} />
        )}

        {activeTab === 'grafana' && (
          <div>
            <div className="mb-4 flex justify-end">
              <a 
                href={`http://localhost:3001/d/fleet-overview?var-hostname=${node.hostname}`} 
                target="_blank" 
                rel="noreferrer"
                className="text-accent hover:underline text-sm font-medium"
              >
                Open in Grafana ↗
              </a>
            </div>
            <GrafanaEmbed url={`http://localhost:3001/d/fleet-overview?var-hostname=${node.hostname}&kiosk`} height="800px" />
          </div>
        )}
      </div>
    </div>
  );
};
