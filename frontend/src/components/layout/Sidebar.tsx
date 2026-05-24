import React from 'react';
import { NavLink } from 'react-router-dom';
import { LayoutDashboard, Server, Activity, ShieldCheck } from 'lucide-react';

export const Sidebar: React.FC = () => {
  const navItems = [
    { to: '/dashboard', icon: LayoutDashboard, label: 'Dashboard' },
    { to: '/nodes', icon: Server, label: 'Nodes' },
    { to: '/metrics', icon: Activity, label: 'Metrics' },
    { to: '/audit', icon: ShieldCheck, label: 'Audit Logs' },
  ];

  return (
    <aside className="w-64 bg-bgCard border-r border-gray-800 flex flex-col h-full">
      <div className="h-16 flex items-center px-6 border-b border-gray-800">
        <Server className="h-6 w-6 text-accent mr-3" />
        <span className="text-xl font-bold text-white tracking-tight">Fleet<span className="text-accent">Manager</span></span>
      </div>
      <nav className="flex-1 py-6 px-3 space-y-1">
        {navItems.map((item) => (
          <NavLink
            key={item.to}
            to={item.to}
            className={({ isActive }) =>
              `flex items-center px-3 py-2.5 rounded-lg text-sm font-medium transition-colors ${
                isActive
                  ? 'bg-accent/10 text-accent'
                  : 'text-textMuted hover:text-white hover:bg-gray-800/50'
              }`
            }
          >
            <item.icon className="h-5 w-5 mr-3 flex-shrink-0" />
            {item.label}
          </NavLink>
        ))}
      </nav>
    </aside>
  );
};
