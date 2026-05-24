import client from './client';

export const fetchNodes = async (status?: string) => {
  const url = status ? `/api/v1/nodes?status=${status}` : '/api/v1/nodes';
  const { data } = await client.get(url);
  return data;
};

export const onboardNode = async (payload: any) => {
  const { data } = await client.post('/api/v1/nodes', payload);
  return data;
};

export const fetchNode = async (id: string) => {
  const { data } = await client.get(`/api/v1/nodes/${id}`);
  return data;
};

export const updateNode = async (id: string, payload: any) => {
  const { data } = await client.patch(`/api/v1/nodes/${id}`, payload);
  return data;
};

export const deleteNode = async (id: string) => {
  await client.delete(`/api/v1/nodes/${id}`);
};

export const executeCommand = async (id: string, command: string, args: string[] = []) => {
  const { data } = await client.post(`/api/v1/nodes/${id}/commands`, { command, args });
  return data;
};
