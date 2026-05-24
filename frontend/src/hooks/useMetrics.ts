import { useDispatch, useSelector } from 'react-redux';
import { RootState } from '../store';
import { fetchFleetSummary, fetchFleetHistory } from '../api/metrics';
import { setFleetHistory } from '../store/metricsSlice';
import { useState, useCallback } from 'react';

export const useMetrics = () => {
  const dispatch = useDispatch();
  const { fleetHistory, nodeSnapshots, realtimeData } = useSelector((state: RootState) => state.metrics);
  const [summary, setSummary] = useState<any>(null);

  const loadSummary = useCallback(async () => {
    const data = await fetchFleetSummary();
    setSummary(data);
  }, []);

  const loadHistory = useCallback(async () => {
    const data = await fetchFleetHistory();
    dispatch(setFleetHistory(data));
  }, [dispatch]);

  return { summary, fleetHistory, nodeSnapshots, realtimeData, loadSummary, loadHistory };
};
