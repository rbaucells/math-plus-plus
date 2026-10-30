import debugpy

debugpy.listen(("localhost", 5678))
print("\ndebugpy listening to localhost:5678, waiting for to connect")
debugpy.wait_for_client()