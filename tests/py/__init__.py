import os

import debugpy

if os.getenv("DEBUG") == "TRUE":
    debugpy.listen(("localhost", 5678))
    print("\ndebugpy listening to localhost:5678, waiting for to connect")
    debugpy.wait_for_client()