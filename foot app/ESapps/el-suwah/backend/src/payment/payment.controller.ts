import { Controller, Post, Body, Headers, BadRequestException } from '@nestjs/common';
import { PaymentService } from './payment.service';
import { Public } from '../common/decorators/public.decorator';

@Controller('payments')
export class PaymentController {
    constructor(private readonly paymentService: PaymentService) { }

    @Post('create-intent')
    async createIntent(@Body() body: { orderId: string, amount: number }) {
        return this.paymentService.createPaymentIntent(body.orderId, body.amount);
    }

    @Public() // Webhooks come from Stripe, not authenticated users
    @Post('webhook')
    async handleWebhook(@Headers('stripe-signature') signature: string, @Body() payload: any) {
        if (!signature) throw new BadRequestException('Missing signature');
        return this.paymentService.handleWebhook(signature, payload);
    }
}
