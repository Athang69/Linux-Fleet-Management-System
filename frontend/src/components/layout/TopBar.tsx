import React from 'react';
import { useAuth } from '../../hooks/useAuth';
import { LogOut, User as UserIcon } from 'lucide-react';

export const TopBar: React.FC = () => {
  const { user, logout } = useAuth();

  return (
    <header className="h-16 bg-bgCard border-b border-gray-800 flex items-center justify-between px-6">
      <div className="flex-1"></div>
      <div className="flex items-center gap-4 text-sm">
        <div className="flex items-center gap-2 text-textMuted bg-gray-800/50 px-3 py-1.5 rounded-full border border-gray-700">
          <UserIcon className="h-4 w-4" />
          <span className="font-medium text-textPrimary">{user?.username}</span>
          <span className="px-1.5 py-0.5 rounded bg-gray-700 text-xs uppercase ml-1">{user?.role}</span>
        </div>
        <button
          onClick={logout}
          className="flex items-center text-textMuted hover:text-white transition-colors"
          title="Logout"
        >
          <LogOut className="h-5 w-5" />
        </button>
      </div>
    </header>
  );
};
