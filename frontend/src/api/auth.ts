import client from './client';

export const login = async (credentials: any) => {
  const { data } = await client.post('/api/v1/auth/login', credentials);
  return data;
};

export const logoutApi = async () => {
  await client.post('/api/v1/auth/logout');
};

export const fetchMe = async () => {
  const { data } = await client.get('/api/v1/auth/me');
  return data;
};
