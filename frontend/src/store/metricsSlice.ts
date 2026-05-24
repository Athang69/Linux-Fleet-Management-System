import { createSlice, PayloadAction } from '@reduxjs/toolkit';

export interface TimeSeriesPoint {
  timestamp: string;
  cpu: number;
  mem: number;
}

export interface MetricSnapshot {
  collected_at: string;
  cpu_percent: number;
  mem_used_bytes: number;
  mem_total_bytes: number;
}

export interface RealtimeMetric {
  cpu_percent: number;
  mem_percent: number;
  net_rx_rate: number;
  net_tx_rate: number;
  load_avg_1m: number;
}

interface MetricsState {
  fleetHistory: TimeSeriesPoint[];
  nodeSnapshots: Record<string, MetricSnapshot[]>;
  realtimeData: Record<string, RealtimeMetric>;
}

const initialState: MetricsState = {
  fleetHistory: [],
  nodeSnapshots: {},
  realtimeData: {},
};

export const metricsSlice = createSlice({
  name: 'metrics',
  initialState,
  reducers: {
    setFleetHistory: (state, action: PayloadAction<TimeSeriesPoint[]>) => {
      state.fleetHistory = action.payload;
    },
    addRealtimeData: (
      state,
      action: PayloadAction<{ nodeId: string; data: RealtimeMetric }>
    ) => {
      state.realtimeData[action.payload.nodeId] = action.payload.data;
    },
    setNodeSnapshots: (
      state,
      action: PayloadAction<{ nodeId: string; snapshots: MetricSnapshot[] }>
    ) => {
      state.nodeSnapshots[action.payload.nodeId] = action.payload.snapshots;
    },
  },
});

export const { setFleetHistory, addRealtimeData, setNodeSnapshots } = metricsSlice.actions;
export default metricsSlice.reducer;
