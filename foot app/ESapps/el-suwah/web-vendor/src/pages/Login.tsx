
import { useState } from 'react';
import { useAuth } from '../context/AuthContext';
import { useNavigate } from 'react-router-dom';

export default function Login() {
    const { login } = useAuth();
    const navigate = useNavigate();
    const [email, setEmail] = useState('');
    const [pass, setPass] = useState('');

    const handleSubmit = async (e: any) => {
        e.preventDefault();
        try {
            await login(email, pass);
            navigate('/dashboard');
        } catch (err) {
            alert('Login Failed');
        }
    };

    return (
        <div className="flex h-screen justify-center items-center bg-gray-100">
            <form onSubmit={handleSubmit} className="p-8 bg-white rounded shadow-md">
                <h2 className="mb-4 text-2xl font-bold">Vendor Portal</h2>
                <input
                    className="block w-full mb-3 p-2 border rounded"
                    placeholder="Email"
                    value={email}
                    onChange={e => setEmail(e.target.value)}
                />
                <input
                    className="block w-full mb-4 p-2 border rounded"
                    type="password"
                    placeholder="Password"
                    value={pass}
                    onChange={e => setPass(e.target.value)}
                />
                <button className="w-full bg-blue-600 text-white p-2 rounded">Login</button>
            </form>
        </div>
    );
}
