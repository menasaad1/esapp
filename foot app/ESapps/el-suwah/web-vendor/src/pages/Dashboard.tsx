
import { useEffect, useState } from 'react';
import api from '../api/axios';

export default function Dashboard() {
    const [orders, setOrders] = useState<any[]>([]);

    useEffect(() => {
        // Mock fetching orders logic
        // api.get('/orders').then(res => setOrders(res.data));
        setOrders([
            { id: '1', total: 50, status: 'CREATED' },
            { id: '2', total: 120, status: 'PREPARING' },
        ]);
    }, []);

    return (
        <div className="p-8">
            <h1 className="text-3xl font-bold mb-6">Vendor Dashboard</h1>
            <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-4">
                {orders.map(order => (
                    <div key={order.id} className="p-4 bg-white border rounded shadow">
                        <h3 className="font-bold">Order #{order.id}</h3>
                        <p>Total: ${order.total}</p>
                        <span className={`px-2 py-1 rounded text-sm ${order.status === 'CREATED' ? 'bg-yellow-100 text-yellow-800' : 'bg-blue-100 text-blue-800'
                            }`}>
                            {order.status}
                        </span>
                        <div className="mt-4 flex gap-2">
                            <button className="bg-green-500 text-white px-3 py-1 rounded text-sm">Accept</button>
                            <button className="bg-red-500 text-white px-3 py-1 rounded text-sm">Reject</button>
                        </div>
                    </div>
                ))}
            </div>
        </div>
    );
}
