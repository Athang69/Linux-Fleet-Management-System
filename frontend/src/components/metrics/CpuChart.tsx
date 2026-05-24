import { AreaChart, Area, XAxis, YAxis, Tooltip, ResponsiveContainer, CartesianGrid } from 'recharts';
import { format } from 'date-fns';

export const CpuChart = ({ data }: { data: any[] }) => {
  return (
    <div className="h-64 w-full">
      <ResponsiveContainer>
        <AreaChart data={data}>
          <defs>
            <linearGradient id="colorCpu" x1="0" y1="0" x2="0" y2="1">
              <stop offset="5%" stopColor="#4a9eff" stopOpacity={0.3}/>
              <stop offset="95%" stopColor="#4a9eff" stopOpacity={0}/>
            </linearGradient>
          </defs>
          <CartesianGrid strokeDasharray="3 3" stroke="#2d3748" vertical={false} />
          <XAxis 
            dataKey="collected_at" 
            tickFormatter={(tick) => format(new Date(tick), 'HH:mm')}
            stroke="#718096"
            tick={{ fill: '#718096', fontSize: 12 }}
          />
          <YAxis domain={[0, 100]} stroke="#718096" tick={{ fill: '#718096', fontSize: 12 }} />
          <Tooltip 
            contentStyle={{ backgroundColor: '#1a202c', borderColor: '#2d3748', color: '#fff' }}
            labelFormatter={(label) => format(new Date(label), 'HH:mm:ss')}
          />
          <Area type="monotone" dataKey="cpu_percent" stroke="#4a9eff" fillOpacity={1} fill="url(#colorCpu)" isAnimationActive={false} />
        </AreaChart>
      </ResponsiveContainer>
    </div>
  );
};
