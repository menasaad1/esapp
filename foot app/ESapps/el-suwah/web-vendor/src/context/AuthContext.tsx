
import { createContext, useContext, useState, useEffect } from 'react';
import api from '../api/axios';

const AuthContext = createContext<any>(null);

export const AuthProvider = ({ children }: { children: React.ReactNode }) => {
    const [user, setUser] = useState<any>(null);

    const login = async (email: string, pass: string) => {
        const res = await api.post('/auth/signin', { email, password: pass });
        localStorage.setItem('access_token', res.data.access_token);
        setUser({ email }); // simplistic
        return res.data;
    };

    return (
        <AuthContext.Provider value={{ user, login }}>
            {children}
        </AuthContext.Provider>
    );
};

export const useAuth = () => useContext(AuthContext);
