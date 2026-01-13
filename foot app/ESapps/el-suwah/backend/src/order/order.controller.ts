import { Controller, Post, Body, UseGuards, Req } from '@nestjs/common';
import { OrderService } from './order.service';
import { CreateOrderDto } from './dto/create-order.dto';
import { Request } from 'express';

@Controller('orders')
export class OrderController {
    constructor(private readonly orderService: OrderService) { }

    @Post()
    create(@Req() req: Request, @Body() createOrderDto: CreateOrderDto) {
        const userId = req.user['sub'];
        return this.orderService.create(userId, createOrderDto);
    }
}
