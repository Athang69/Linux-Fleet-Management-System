import { useEffect, useRef, useState, useCallback } from 'react';
import { useDispatch, useSelector } from 'react-redux';
import { RootState } from '../store';
import { updateNodeStatus } from '../store/nodesSlice';
import { addRealtimeData } from '../store/metricsSlice';

export const useWebSocket = () => {
  const [connected, setConnected] = useState(false);
  const ws = useRef<WebSocket | null>(null);
  const reconnectTimeout = useRef<any>();
  const backoff = useRef(1000);
  const token = useSelector((state: RootState) => state.auth.token);
  const dispatch = useDispatch();

  const connect = useCallback(() => {
    if (!token) return;
    
    let host = import.meta.env.VITE_API_URL || 'http://localhost:8080';
    host = host.replace('http://', 'ws://').replace('https://', 'wss://');
    
    ws.current = new WebSocket(`${host}/ws/metrics?token=${token}`);

    ws.current.onopen = () => {
      setConnected(true);
      backoff.current = 1000;
    };

    ws.current.onmessage = (event) => {
      try {
        const data = JSON.parse(event.data);
        if (data.type === 'metrics_update' && data.nodes) {
          data.nodes.forEach((n: any) => {
            dispatch(updateNodeStatus({ id: n.node_id, status: n.status, cpu_percent: n.cpu_percent, mem_percent: n.mem_percent }));
            dispatch(addRealtimeData({ nodeId: n.node_id, data: n }));
          });
        } else if (data.type === 'node_metrics_update' && data.node) {
          const n = data.node;
          dispatch(updateNodeStatus({ id: n.node_id, status: n.status, cpu_percent: n.cpu_percent, mem_percent: n.mem_percent }));
          dispatch(addRealtimeData({ nodeId: n.node_id, data: n }));
        }
      } catch (e) {
        console.error('WS parse error', e);
      }
    };

    ws.current.onclose = () => {
      setConnected(false);
      reconnectTimeout.current = setTimeout(() => {
        backoff.current = Math.min(backoff.current * 2, 30000);
        connect();
      }, backoff.current);
    };
  }, [token, dispatch]);

  useEffect(() => {
    connect();
    return () => {
      if (reconnectTimeout.current) clearTimeout(reconnectTimeout.current);
      if (ws.current) ws.current.close();
    };
  }, [connect]);

  const sendMessage = (msg: object) => {
    if (ws.current && ws.current.readyState === WebSocket.OPEN) {
      ws.current.send(JSON.stringify(msg));
    }
  };

  return { connected, sendMessage };
};
