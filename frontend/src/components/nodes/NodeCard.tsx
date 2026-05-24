import React from 'react';
import { Link } from 'react-router-dom';
import { StatusBadge } from '../common/StatusBadge';
import { Node } from '../../store/nodesSlice';
import { Cpu, HardDrive, Clock } from 'lucide-react';

interface Props {
  node: Node;
}

export const NodeCard: React.FC<Props> = ({ node }) => {
  return (
    <Link to={`/nodes/${node.id}`} className="block bg-bgCard border border-gray-800 rounded-lg p-5 hover:border-gray-600 transition-colors group">
      <div className="flex justify-between items-start mb-4">
        <div>
          <h3 className="text-lg font-medium text-white group-hover:text-accent transition-colors">{node.hostname}</h3>
          <p className="text-sm text-textMuted font-mono mt-1">{node.ip_address}</p>
        </div>
        <StatusBadge status={node.status} />
      </div>
      
      <div className="grid grid-cols-2 gap-4 mt-6">
        <div className="flex items-center gap-2">
          <Cpu className="h-4 w-4 text-textMuted" />
          <span className="text-sm text-white font-mono">{node.cpu_percent.toFixed(1)}%</span>
        </div>
        <div className="flex items-center gap-2">
          <HardDrive className="h-4 w-4 text-textMuted" />
          <span className="text-sm text-white font-mono">
            {node.mem_used_bytes ? (node.mem_used_bytes / 1024 / 1024 / 1024).toFixed(1) + ' GB' : 'N/A'}
          </span>
        </div>
      </div>
      <div className="mt-4 pt-4 border-t border-gray-800/50 flex items-center gap-2 text-xs text-textMuted">
        <Clock className="h-3 w-3" />
        <span>Last seen: {node.last_seen ? new Date(node.last_seen).toLocaleString() : 'Never'}</span>
      </div>
    </Link>
  );
};
