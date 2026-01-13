import {
    WebSocketGateway,
    WebSocketServer,
    SubscribeMessage,
    OnGatewayConnection,
    OnGatewayDisconnect,
    MessageBody,
    ConnectedSocket,
} from '@nestjs/websockets';
import { Server, Socket } from 'socket.io';
import { Logger, UseGuards } from '@nestjs/common';
import { JwtService } from '@nestjs/jwt';
import { ConfigService } from '@nestjs/config';

@WebSocketGateway({
    cors: {
        origin: '*',
    },
})
export class EventsGateway implements OnGatewayConnection, OnGatewayDisconnect {
    @WebSocketServer()
    server: Server;

    private readonly logger = new Logger(EventsGateway.name);

    constructor(
        private jwtService: JwtService,
        private configService: ConfigService,
    ) { }

    async handleConnection(client: Socket) {
        try {
            const token = client.handshake.auth.token?.split(' ')[1];
            if (!token) {
                throw new Error('No token');
            }
            const payload = this.jwtService.verify(token, {
                secret: this.configService.get('AT_SECRET'),
            });
            client.data.user = payload;

            // Join private user room
            await client.join(`user_${payload.sub}`);
            this.logger.log(`Client connected: ${payload.sub}`);
        } catch (e) {
            this.logger.error('Connection rejected', e.message);
            client.disconnect();
        }
    }

    handleDisconnect(client: Socket) {
        this.logger.log(`Client disconnected: ${client.id}`);
    }

    @SubscribeMessage('join_room')
    handleJoinRoom(
        @MessageBody() room: string,
        @ConnectedSocket() client: Socket,
    ) {
        // Add logic to verify if user CAN join this room
        client.join(room);
        this.logger.log(`Client ${client.data.user?.sub} joined ${room}`);
        return { event: 'joined', data: room };
    }

    @SubscribeMessage('driver_location')
    handleDriverLocation(
        @MessageBody() data: { lat: number; lng: number; orderId?: string },
        @ConnectedSocket() client: Socket,
    ) {
        // Broadcast to specific order room or tracking room
        if (data.orderId) {
            this.server.to(`order_${data.orderId}`).emit('driver_moved', {
                driverId: client.data.user.sub,
                lat: data.lat,
                lng: data.lng,
            });
        }
    }

    // Helper to emit events from other services
    emitToRoom(room: string, event: string, data: any) {
        this.server.to(room).emit(event, data);
    }
}
