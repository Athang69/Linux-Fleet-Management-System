import { AreaChart, Area, XAxis, YAxis, Tooltip, ResponsiveContainer, CartesianGrid } from 'recharts';
import { format } from 'date-fns';

export const MemoryChart = ({ data }: { data: any[] }) => {
  return (
    <div className="h-64 w-full">
      <ResponsiveContainer>
        <AreaChart data={data}>
          <defs>
            <linearGradient id="colorMem" x1="0" y1="0" x2="0" y2="1">
              <stop offset="5%" stopColor="#9f7aea" stopOpacity={0.3}/>
              <stop offset="95%" stopColor="#9f7aea" stopOpacity={0}/>
            </linearGradient>
          </defs>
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
            tickFormatter={(val) => `${(val / 1024 / 1024 / 1024).toFixed(1)}GB`}
          />
          <Tooltip 
            contentStyle={{ backgroundColor: '#1a202c', borderColor: '#2d3748', color: '#fff' }}
            labelFormatter={(label) => format(new Date(label), 'HH:mm:ss')}
            formatter={(value: number) => [`${(value / 1024 / 1024 / 1024).toFixed(2)} GB`, 'Used']}
          />
          <Area type="monotone" dataKey="mem_used_bytes" stroke="#9f7aea" fillOpacity={1} fill="url(#colorMem)" isAnimationActive={false} />
        </AreaChart>
      </ResponsiveContainer>
    </div>
  );
};
