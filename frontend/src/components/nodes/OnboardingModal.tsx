import React, { useState, useEffect } from 'react';
import { onboardNode, fetchNode } from '../../api/nodes';
import { X, Copy, Check } from 'lucide-react';

export const OnboardingModal = ({ onClose }: { onClose: () => void }) => {
  const [hostname, setHostname] = useState('');
  const [ipAddress, setIpAddress] = useState('');
  const [sshPort, setSshPort] = useState(22);
  const [agentPort, setAgentPort] = useState(9200);
  const [command, setCommand] = useState('');
  const [nodeId, setNodeId] = useState('');
  const [copied, setCopied] = useState(false);
  const [status, setStatus] = useState('pending');
  const [error, setError] = useState('');

  const handleSubmit = async (e: React.FormEvent) => {
    e.preventDefault();
    setError('');
    console.log('Onboarding node:', { hostname, ipAddress });
    try {
      const res = await onboardNode({ hostname, ip_address: ipAddress, ssh_port: sshPort, agent_port: agentPort });
      console.log('Onboarding response:', res);
      setCommand(res.onboarding_command);
      setNodeId(res.node_id);
    } catch (e: any) {
      console.error('Onboarding failed:', e);
      setError(e.response?.data?.error || 'Failed to generate onboarding command. Check backend logs.');
    }
  };

  const copyToClipboard = () => {
    navigator.clipboard.writeText(command);
    setCopied(true);
    setTimeout(() => setCopied(false), 2000);
  };

  useEffect(() => {
    if (!nodeId) return;
    const intv = setInterval(async () => {
      const n = await fetchNode(nodeId);
      if (n.status === 'online') {
        setStatus('online');
        clearInterval(intv);
        setTimeout(onClose, 2000); // auto close on success
      }
    }, 5000);
    return () => clearInterval(intv);
  }, [nodeId, onClose]);

  return (
    <div className="fixed inset-0 bg-black/70 flex items-center justify-center z-50 p-4">
      <div className="bg-bgCard border border-gray-800 rounded-lg max-w-2xl w-full shadow-2xl overflow-hidden">
        <div className="flex justify-between items-center px-6 py-4 border-b border-gray-800">
          <h2 className="text-xl font-bold text-white">Add New Node</h2>
          <button onClick={onClose} className="text-textMuted hover:text-white"><X className="h-5 w-5" /></button>
        </div>
        
        <div className="p-6">
          {error && (
            <div className="mb-4 bg-red-900/30 border border-red-800 text-red-400 px-4 py-3 rounded text-sm">
              {error}
            </div>
          )}
          {!command ? (
            <form onSubmit={handleSubmit} className="space-y-4">
              <div className="grid grid-cols-2 gap-4">
                <div>
                  <label className="block text-sm font-medium text-textMuted mb-1">Hostname</label>
                  <input type="text" required value={hostname} onChange={e => setHostname(e.target.value)} className="w-full bg-bgPrimary border border-gray-700 text-white rounded p-2.5" />
                </div>
                <div>
                  <label className="block text-sm font-medium text-textMuted mb-1">IP Address</label>
                  <input type="text" required value={ipAddress} onChange={e => setIpAddress(e.target.value)} className="w-full bg-bgPrimary border border-gray-700 text-white rounded p-2.5" />
                </div>
                <div>
                  <label className="block text-sm font-medium text-textMuted mb-1">SSH Port</label>
                  <input type="number" required value={sshPort} onChange={e => setSshPort(parseInt(e.target.value))} className="w-full bg-bgPrimary border border-gray-700 text-white rounded p-2.5" />
                </div>
                <div>
                  <label className="block text-sm font-medium text-textMuted mb-1">Agent Port</label>
                  <input type="number" required value={agentPort} onChange={e => setAgentPort(parseInt(e.target.value))} className="w-full bg-bgPrimary border border-gray-700 text-white rounded p-2.5" />
                </div>
              </div>
              <div className="pt-4 flex justify-end">
                <button type="submit" className="bg-accent hover:bg-accent/90 text-white px-4 py-2 rounded-md font-medium">Generate Command</button>
              </div>
            </form>
          ) : (
            <div className="space-y-6">
              <p className="text-textMuted text-sm">Run this command as root on the target node to install and start the agent:</p>
              <div className="relative">
                <pre className="bg-bgPrimary p-4 rounded border border-gray-700 text-accent font-mono text-sm overflow-x-auto whitespace-pre-wrap">{command}</pre>
                <button onClick={copyToClipboard} className="absolute top-2 right-2 p-2 bg-gray-800 hover:bg-gray-700 text-white rounded shadow transition-colors">
                  {copied ? <Check className="h-4 w-4 text-green-400" /> : <Copy className="h-4 w-4" />}
                </button>
              </div>
              
              <div className="flex items-center justify-center p-6 border border-gray-800 rounded bg-bgPrimary/50">
                {status === 'pending' ? (
                  <div className="flex items-center gap-3 text-warning animate-pulse">
                    <span className="w-3 h-3 rounded-full bg-warning"></span>
                    Waiting for agent heartbeat...
                  </div>
                ) : (
                  <div className="flex items-center gap-3 text-online">
                    <Check className="h-5 w-5" />
                    Agent connected successfully!
                  </div>
                )}
              </div>
            </div>
          )}
        </div>
      </div>
    </div>
  );
};
