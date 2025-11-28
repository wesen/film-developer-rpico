"""MicroPython firmware collection for the film developer projects."""

import os
import sys

_BASE = os.path.dirname(__file__)
if _BASE not in sys.path:
    sys.path.insert(0, _BASE)

