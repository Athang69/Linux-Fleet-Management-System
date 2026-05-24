import React from 'react';

interface Props {
  status: string;
}

export const StatusBadge: React.FC<Props> = ({ status }) => {
  let colorClass = 'bg-gray-500 text-gray-200';
  let dotClass = 'bg-gray-400';

  if (status === 'online') {
    colorClass = 'bg-green-900/30 text-online';
    dotClass = 'bg-online';
  } else if (status === 'offline') {
    colorClass = 'bg-red-900/30 text-offline';
    dotClass = 'bg-offline';
  } else if (status === 'pending') {
    colorClass = 'bg-yellow-900/30 text-warning';
    dotClass = 'bg-warning';
  }

  return (
    <span className={`inline-flex items-center gap-1.5 px-2.5 py-0.5 rounded-full text-xs font-medium ${colorClass}`}>
      <span className={`w-1.5 h-1.5 rounded-full ${dotClass}`}></span>
      {status.charAt(0).toUpperCase() + status.slice(1)}
    </span>
  );
};
