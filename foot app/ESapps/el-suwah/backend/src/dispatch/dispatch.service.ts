import { Injectable, Logger } from '@nestjs/common';
import { PrismaService } from '../prisma/prisma.service';

@Injectable()
export class DispatchService {
    private readonlylogger = new Logger(DispatchService.name);

    constructor(private prisma: PrismaService) { }

    async dispatchOrder(orderId: string) {
        this.logger.log(`Finding driver for order: ${orderId}`);

        // 1. Get Order Location (Vendor)
        const order = await this.prisma.order.findUnique({
            where: { id: orderId },
            include: { vendor: true },
        });

        if (!order) return;

        // 2. Find online drivers (Mocking geospatial query for now)
        // In real PostGIS: ST_DWithin(location, vendor_loc, 5000)
        const availableDriver = await this.prisma.driverProfile.findFirst({
            where: {
                isOnline: true,
            },
        });

        if (availableDriver) {
            // 3. Assign Driver
            await this.prisma.order.update({
                where: { id: orderId },
                data: { driverId: availableDriver.userId },
            });
            // 4. Notify Driver (WebSockets - Future Step)
            this.logger.log(`Assigned driver ${availableDriver.userId} to order ${orderId}`);
            return availableDriver;
        } else {
            this.logger.warn(`No drivers available for order ${orderId}`);
            return null;
        }
    }
}
