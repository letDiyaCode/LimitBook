from fastapi import FastAPI


from schema.order import orderRequest

app = FastAPI(
    title = "LimitBook API",
    description = "Backend API for the limitbook trading platform",
    version = "1.0.0"
)

@app.get("/")
def root():
    return {
        "message" : "Welcome to LimitBook order API",
        "status" : "Running"
    }

@app.get("/health")
def health_check():
    return {
        "status" : "healthy"
    }


@app.post("/order", response_model=orderRequest)
def place_order(order: orderRequest):
    pass     # will implement using schema when actual engine response come
