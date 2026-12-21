import sqlite3
from contextlib import closing
from flask import Flask, request

app = Flask(__name__)


@app.post("/orders")
def create_order():
    data = request.get_json()
    # TODO: Return the order ID and customer name
    with closing(sqlite3.connect("orders.db")) as db:
        db.execute(
            "INSERT INTO orders (request_id, customer_name) VALUES (?, ?)",
            (data["request_id"], data["customer_name"]),
        )
        db.commit()
        return {"request_id": data["request_id"], "customer_name": data["customer_name"]}
