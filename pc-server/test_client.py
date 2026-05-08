#!/usr/bin/env python3
import asyncio
import websockets

async def test():
    uri = "ws://localhost:8080"
    async with websockets.connect(uri) as websocket:
        print("Connected to gamepad server")
        # Wait for 5 seconds to receive any messages
        try:
            for _ in range(5):
                msg = await asyncio.wait_for(websocket.recv(), timeout=1.0)
                print(f"Received {len(msg)} bytes: {msg.hex()}")
        except asyncio.TimeoutError:
            print("No messages received (no gamepad connected?)")
        except Exception as e:
            print(f"Error: {e}")

asyncio.run(test())
