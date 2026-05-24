import React, { useEffect, useState } from 'react';
import { useDispatch, useSelector } from 'react-redux';
import { fetchNodes } from '../api/nodes';
import { setNodes, Node } from '../store/nodesSlice';
import { RootState } from '../store';
import { NodeCard } from '../components/nodes/NodeCard';
import { OnboardingModal } from '../components/nodes/OnboardingModal';
import { Plus } from 'lucide-react';

export const NodesPage: React.FC = () => {
  const dispatch = useDispatch();
  const nodes = useSelector((state: RootState) => state.nodes.nodes);
  const [filter, setFilter] = useState('');
  const [showModal, setShowModal] = useState(false);

  const loadNodes = () => {
    fetchNodes(filter || undefined).then(data => dispatch(setNodes(data)));
  };

  useEffect(() => {
    loadNodes();
    const interval = setInterval(loadNodes, 10000);
    return () => clearInterval(interval);
  }, [filter, dispatch]);

  return (
    <div className="space-y-6">
      <div className="flex justify-between items-center">
        <h1 className="text-2xl font-bold text-white">Fleet Nodes</h1>
        <div className="flex gap-4">
          <select
            value={filter}
            onChange={(e) => setFilter(e.target.value)}
            className="bg-bgCard border border-gray-700 text-white text-sm rounded-md focus:ring-accent focus:border-accent block w-full p-2.5"
          >
            <option value="">All Statuses</option>
            <option value="online">Online</option>
            <option value="offline">Offline</option>
            <option value="pending">Pending</option>
          </select>
          <button
            onClick={() => setShowModal(true)}
            className="flex items-center gap-2 bg-accent hover:bg-accent/90 text-white px-4 py-2 rounded-md font-medium transition-colors whitespace-nowrap"
          >
            <Plus className="h-4 w-4" /> Add Node
          </button>
        </div>
      </div>

      <div className="grid grid-cols-1 md:grid-cols-2 xl:grid-cols-3 gap-6">
        {nodes.map((node: Node) => (
          <NodeCard key={node.id} node={node} />
        ))}
        {nodes.length === 0 && (
          <div className="col-span-full py-12 text-center text-textMuted">
            No nodes found. Add a node to get started.
          </div>
        )}
      </div>

      {showModal && <OnboardingModal onClose={() => { setShowModal(false); loadNodes(); }} />}
    </div>
  );
};
