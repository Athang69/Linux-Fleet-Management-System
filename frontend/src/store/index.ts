import { configureStore } from '@reduxjs/toolkit';
import authReducer from './authSlice';
import nodesReducer from './nodesSlice';
import metricsReducer from './metricsSlice';

export const store = configureStore({
  reducer: {
    auth: authReducer,
    nodes: nodesReducer,
    metrics: metricsReducer,
  },
});

export type RootState = ReturnType<typeof store.getState>;
export type AppDispatch = typeof store.dispatch;
