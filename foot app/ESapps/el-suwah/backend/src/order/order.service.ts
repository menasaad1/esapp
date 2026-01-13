import { Injectable, NotFoundException } from '@nestjs/common';
import { PrismaService } from '../prisma/prisma.service';
import { CreateOrderDto } from './dto/create-order.dto';

@Injectable()
export class OrderService {
    constructor(private prisma: PrismaService) { }

    async create(userId: string, dto: CreateOrderDto) {
        // 1. Verify Vendor exists
        const vendor = await this.prisma.vendor.findUnique({
            where: { id: dto.vendorId },
        });
        if (!vendor) throw new NotFoundException('Vendor not found');

        // 2. Fetch Products to calculate total
        let total = 0;
        const orderItemsData = [];

        for (const item of dto.items) {
            const product = await this.prisma.product.findUnique({
                where: { id: item.productId },
            });
            if (!product) throw new NotFoundException(`Product ${item.productId} not found`);

            const itemTotal = Number(product.price) * item.quantity;
            total += itemTotal;

            orderItemsData.push({
                productId: item.productId,
                quantity: item.quantity,
                price: product.price, // Snapshot price
            });
        }

        // 3. Create Order
        const order = await this.prisma.order.create({
            data: {
                userId: userId,
                vendorId: dto.vendorId,
                total: total,
                items: {
                    create: orderItemsData,
                },
            },
            include: {
                items: true,
            },
        });

        return order;
    }
}
