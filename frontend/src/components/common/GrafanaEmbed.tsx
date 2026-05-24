import React, { useState } from 'react';
import { Loader2 } from 'lucide-react';

interface Props {
  url: string;
  height?: string;
}

export const GrafanaEmbed: React.FC<Props> = ({ url, height = '400px' }) => {
  const [loading, setLoading] = useState(true);

  return (
    <div className="relative w-full border border-gray-800 rounded-lg overflow-hidden bg-bgCard" style={{ height }}>
      {loading && (
        <div className="absolute inset-0 flex items-center justify-center bg-bgCard z-10">
          <Loader2 className="h-8 w-8 text-accent animate-spin" />
        </div>
      )}
      <iframe
        src={url}
        width="100%"
        height="100%"
        frameBorder="0"
        onLoad={() => setLoading(false)}
        className="absolute inset-0"
        title="Grafana Dashboard"
      />
    </div>
  );
};
