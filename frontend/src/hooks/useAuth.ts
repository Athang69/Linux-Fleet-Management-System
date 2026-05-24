import { useDispatch, useSelector } from 'react-redux';
import { RootState } from '../store';
import { login, logoutApi, fetchMe } from '../api/auth';
import { setCredentials, logout } from '../store/authSlice';

export const useAuth = () => {
  const dispatch = useDispatch();
  const { user, token, isAuthenticated } = useSelector((state: RootState) => state.auth);

  const handleLogin = async (credentials: any) => {
    const data = await login(credentials);
    dispatch(setCredentials({ user: data.user, token: data.token }));
  };

  const handleLogout = async () => {
    try {
      await logoutApi();
    } finally {
      dispatch(logout());
    }
  };

  const checkAuth = async () => {
    if (token) {
      try {
        const data = await fetchMe();
        dispatch(setCredentials({ user: data, token }));
      } catch {
        dispatch(logout());
      }
    }
  };

  return { user, token, isAuthenticated, login: handleLogin, logout: handleLogout, checkAuth };
};
