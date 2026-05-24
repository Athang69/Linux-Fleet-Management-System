import { createSlice, PayloadAction } from '@reduxjs/toolkit';

export interface Node {
  id: string;
  hostname: string;
  ip_address: string;
  status: string;
  cpu_percent: number;
  mem_used_bytes: number;
  last_seen?: string;
}

interface NodesState {
  nodes: Node[];
  selectedNodeId: string | null;
  loading: boolean;
  error: string | null;
}

const initialState: NodesState = {
  nodes: [],
  selectedNodeId: null,
  loading: false,
  error: null,
};

export const nodesSlice = createSlice({
  name: 'nodes',
  initialState,
  reducers: {
    setNodes: (state, action: PayloadAction<Node[]>) => {
      state.nodes = action.payload;
    },
    selectNode: (state, action: PayloadAction<string>) => {
      state.selectedNodeId = action.payload;
    },
    updateNodeStatus: (
      state,
      action: PayloadAction<{ id: string; status: string; cpu_percent: number; mem_percent: number }>
    ) => {
      const node = state.nodes.find((n) => n.id === action.payload.id);
      if (node) {
        node.status = action.payload.status;
        node.cpu_percent = action.payload.cpu_percent;
      }
    },
  },
});

export const { setNodes, selectNode, updateNodeStatus } = nodesSlice.actions;
export default nodesSlice.reducer;
