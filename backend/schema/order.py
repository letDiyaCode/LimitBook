from pydantic import BaseModel, Field, model_validator
from typing import Literal

class orderRequest(BaseModel):
    symbol: str = Field(..., min_length = 1)

    side : Literal["BUY", "SELL"] = Field(...)

    price : int = Field(..., gt = 0)

    quantity : int = Field(..., gt = 0)


    
class OrderResponse(BaseModel):
    # field level validator 
    order_id: str = Field(..., min_length=1)
    symbol: str = Field(..., min_length=1)
    side: Literal["BUY", "SELL"] = Field(...)
    price: int = Field(..., gt=0)
    quantity: int = Field(..., gt=0)
    filled_quantity: int = Field(..., ge=0)
    remaining_quantity: int = Field(..., ge=0)
    status: Literal["OPEN", "PARTIALLY_FILLED", "FILLED", "CANCELLED"]

    # model level validator 
    @model_validator(mode="after")
    def validate_order_state(self):
        if self.filled_quantity + self.remaining_quantity != self.quantity:
            raise ValueError(
                "Filled quantity + remaining quantity must equal total quantity"
            )

        if self.status == "OPEN" and self.filled_quantity != 0:
            raise ValueError("An OPEN order cannot have filled quantity")

        if self.status == "PARTIALLY_FILLED":
            if not (0 < self.filled_quantity < self.quantity):
                raise ValueError("PARTIALLY_FILLED order must have partial execution")

        if self.status == "FILLED" and self.remaining_quantity != 0:
            raise ValueError("A FILLED order must have zero remaining quantity")

        if self.status == "CANCELLED" and self.remaining_quantity == 0:
            raise ValueError("A CANCELLED order must have unfilled quantity")

        return self

