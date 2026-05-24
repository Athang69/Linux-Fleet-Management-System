import React, { useState } from 'react';
import { X, AlertTriangle } from 'lucide-react';

interface Props {
  message: string;
}

export const AlertBanner: React.FC<Props> = ({ message }) => {
  const [dismissed, setDismissed] = useState(false);

  if (dismissed || !message) return null;

  return (
    <div className="bg-red-900/80 border-b border-red-700 px-4 py-3 flex items-center justify-between text-white shadow-sm">
      <div className="flex items-center gap-2">
        <AlertTriangle className="h-5 w-5 text-red-300" />
        <span className="text-sm font-medium">{message}</span>
      </div>
      <button onClick={() => setDismissed(true)} className="text-red-300 hover:text-white transition-colors">
        <X className="h-5 w-5" />
      </button>
    </div>
  );
};
