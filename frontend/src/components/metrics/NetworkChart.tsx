import { LineChart, Line, XAxis, YAxis, Tooltip, ResponsiveContainer, CartesianGrid, Legend } from 'recharts';
import { format } from 'date-fns';

export const NetworkChart = ({ data }: { data: any[] }) => {
  return (
    <div className="h-64 w-full">
      <ResponsiveContainer>
        <LineChart data={data}>
          <CartesianGrid strokeDasharray="3 3" stroke="#2d3748" vertical={false} />
          <XAxis 
            dataKey="collected_at" 
            tickFormatter={(tick) => format(new Date(tick), 'HH:mm')}
            stroke="#718096"
            tick={{ fill: '#718096', fontSize: 12 }}
          />
          <YAxis 
            stroke="#718096" 
            tick={{ fill: '#718096', fontSize: 12 }}
            tickFormatter={(val) => `${(val / 1024 / 1024).toFixed(1)}MB`}
          />
          <Tooltip 
            contentStyle={{ backgroundColor: '#1a202c', borderColor: '#2d3748', color: '#fff' }}
            labelFormatter={(label) => format(new Date(label), 'HH:mm:ss')}
            formatter={(value: number) => [`${(value / 1024 / 1024).toFixed(2)} MB/s`, '']}
          />
          <Legend />
          <Line type="monotone" name="RX Rate" dataKey="net_rx_bytes" stroke="#48bb78" dot={false} isAnimationActive={false} />
          <Line type="monotone" name="TX Rate" dataKey="net_tx_bytes" stroke="#ed8936" dot={false} isAnimationActive={false} />
        </LineChart>
      </ResponsiveContainer>
    </div>
  );
};
