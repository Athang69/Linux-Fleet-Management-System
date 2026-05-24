import { useState } from 'react';
import { executeCommand } from '../../api/nodes';
import { Terminal as TerminalIcon, Play, Loader2 } from 'lucide-react';

export const CommandTerminal = ({ nodeId }: { nodeId: string }) => {
  const commands = [
    'top_snapshot', 'df', 'free', 'ps_aux', 'netstat', 'dmesg_tail', 'systemctl_status'
  ];
  
  const [selectedCmd, setSelectedCmd] = useState(commands[0]);
  const [args, setArgs] = useState('');
  const [history, setHistory] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);

  const handleExecute = async () => {
    if (!selectedCmd) return;
    setLoading(true);
    try {
      const argList = args.trim() ? args.split(' ') : [];
      const res = await executeCommand(nodeId, selectedCmd, argList);
      setHistory(prev => [{ cmd: `${selectedCmd} ${args}`, res, time: new Date() }, ...prev]);
    } catch (e: any) {
      setHistory(prev => [{ cmd: `${selectedCmd} ${args}`, error: e.response?.data?.error || 'Execution failed', time: new Date() }, ...prev]);
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="bg-bgCard border border-gray-800 rounded-lg overflow-hidden flex flex-col h-[600px]">
      <div className="p-4 border-b border-gray-800 bg-gray-900/50 flex items-center gap-4">
        <div className="flex items-center gap-2 text-accent">
          <TerminalIcon className="h-5 w-5" />
          <span className="font-semibold">Terminal</span>
        </div>
        <select 
          value={selectedCmd} 
          onChange={(e) => setSelectedCmd(e.target.value)}
          className="bg-bgPrimary border border-gray-700 text-white text-sm rounded focus:ring-accent focus:border-accent p-2"
        >
          {commands.map(c => <option key={c} value={c}>{c}</option>)}
        </select>
        <input 
          type="text" 
          placeholder="Optional arguments..." 
          value={args} 
          onChange={(e) => setArgs(e.target.value)}
          className="flex-1 bg-bgPrimary border border-gray-700 text-white text-sm rounded focus:ring-accent focus:border-accent p-2 font-mono"
        />
        <button 
          onClick={handleExecute} 
          disabled={loading}
          className="bg-accent hover:bg-accent/90 text-white px-4 py-2 rounded font-medium flex items-center gap-2 disabled:opacity-50"
        >
          {loading ? <Loader2 className="h-4 w-4 animate-spin" /> : <Play className="h-4 w-4" />}
          Execute
        </button>
      </div>
      
      <div className="flex-1 p-4 bg-[#0d1117] overflow-y-auto font-mono text-sm custom-scrollbar">
        {history.map((item, i) => (
          <div key={i} className="mb-6 last:mb-0">
            <div className="flex items-center gap-2 text-gray-500 mb-2">
              <span>[{item.time.toLocaleTimeString()}]</span>
              <span className="text-accent">$ {item.cmd}</span>
            </div>
            {item.error ? (
              <div className="text-red-400 whitespace-pre-wrap">{item.error}</div>
            ) : (
              <div className="space-y-2">
                {item.res.stdout && <div className="text-gray-300 whitespace-pre-wrap">{item.res.stdout}</div>}
                {item.res.stderr && <div className="text-yellow-400 whitespace-pre-wrap">{item.res.stderr}</div>}
                <div className={`text-xs ${item.res.exit_code === 0 ? 'text-green-500' : 'text-red-500'}`}>
                  Exited with code {item.res.exit_code} in {item.res.duration_ms}ms
                </div>
              </div>
            )}
          </div>
        ))}
        {history.length === 0 && (
          <div className="text-gray-600 italic">Select a command and click Execute to view output.</div>
        )}
      </div>
    </div>
  );
};
