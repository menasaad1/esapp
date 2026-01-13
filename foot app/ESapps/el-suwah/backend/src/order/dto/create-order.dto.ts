import { IsString, IsNotEmpty, IsArray, ValidateNested, IsInt, IsUUID } from 'class-validator';
import { Type } from 'class-transformer';

class OrderItemDto {
    @IsUUID()
    productId: string;

    @IsInt()
    quantity: number;
}

export class CreateOrderDto {
    @IsUUID()
    vendorId: string;

    @IsArray()
    @ValidateNested({ each: true })
    @Type(() => OrderItemDto)
    items: OrderItemDto[];
}
