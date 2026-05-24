import React, { useEffect, useMemo } from 'react';
import { Outlet } from 'react-router-dom';
import { Sidebar } from './Sidebar';
import { TopBar } from './TopBar';
import { useAuth } from '../../hooks/useAuth';
import { AlertBanner } from '../common/AlertBanner';
import { useSelector } from 'react-redux';
import { RootState } from '../../store';
import { useWebSocket } from '../../hooks/useWebSocket';

export const Layout: React.FC = () => {
  const { checkAuth } = useAuth();
  const nodes = useSelector((state: RootState) => state.nodes.nodes);
  
  // init websocket globally
  useWebSocket();

  useEffect(() => {
    checkAuth();
  }, []);

  const alertMessage = useMemo(() => {
    const highCpu = nodes.find(n => n.cpu_percent > 85);
    const highMem = nodes.find(n => n.mem_used_bytes > 0 && n.cpu_percent > 90); // simple mock condition
    if (highCpu) return `High CPU detected on ${highCpu.hostname} (${highCpu.cpu_percent.toFixed(1)}%)`;
    if (highMem) return `High Memory usage detected on ${highMem.hostname}`;
    return '';
  }, [nodes]);

  return (
    <div className="flex h-screen bg-bgPrimary overflow-hidden">
      <Sidebar />
      <div className="flex flex-col flex-1 min-w-0">
        <TopBar />
        <AlertBanner message={alertMessage} />
        <main className="flex-1 overflow-y-auto p-6 scroll-smooth">
          <div className="max-w-7xl mx-auto">
            <Outlet />
          </div>
        </main>
      </div>
    </div>
  );
};
