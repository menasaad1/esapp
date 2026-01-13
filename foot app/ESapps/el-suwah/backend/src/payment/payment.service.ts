import { Injectable, Logger } from '@nestjs/common';
import { PrismaService } from '../prisma/prisma.service';
import { OrderService } from '../order/order.service';

@Injectable()
export class PaymentService {
    private readonly logger = new Logger(PaymentService.name);

    constructor(
        private prisma: PrismaService,
        private orderService: OrderService,
    ) { }

    async createPaymentIntent(orderId: string, amount: number) {
        // Mock interaction with Stripe
        this.logger.log(`Creating Payment Intent for Order: ${orderId}, Amount: ${amount}`);

        // Create a local Payment record
        /*
        await this.prisma.payment.create({
          data: {
            orderId,
            method: 'CARD', 
            status: 'PENDING',
            transactionId: 'pi_mock_' + Math.random().toString(36).substring(7),
          }
        });
        */

        // Return mock client secret
        return {
            clientSecret: 'mock_client_secret_xyz',
        };
    }

    async handleWebhook(signature: string, payload: any) {
        // Verify signature (mock)
        if (signature !== 'expected_signature') {
            // throw new ForbiddenException('Invalid signature');
        }

        const { type, data } = payload;

        if (type === 'payment_intent.succeeded') {
            const transactionId = data.id;
            // In real app, we'd use metadata to link back to orderId
            // For MVP, we'll assume we find the payment by transactionId
            this.logger.log(`Payment Succeeded: ${transactionId}`);

            // Update Payment Record -> SUCCESS
            // Update Order Status -> ACCEPTED
        }

        return { received: true };
    }
}
