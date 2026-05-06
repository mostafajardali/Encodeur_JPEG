import pytest
import json
from pathlib import Path
from filelock import FileLock

ROOT_DIR = Path(__file__).parent.parent
METRICS_FILE = ROOT_DIR / "metrics.json"
LOCK_FILE = str(ROOT_DIR / "metrics.json.lock")

@pytest.fixture(scope="session")
def add_metric():
    def _add(category, scenario, metric, value, is_failed, rnd=2):
        with FileLock(LOCK_FILE):
            if METRICS_FILE.exists():
                with open(METRICS_FILE, "r") as f:
                    try:
                        session_data = json.load(f)
                    except json.JSONDecodeError:
                        session_data = {}
            else:
                session_data = {}
            # Dico category/scenario/metric
            cat = session_data.setdefault(category, {})
            sce = cat.setdefault(scenario, {})
            sce[metric] = {"val": round(value, rnd), "fail": bool(is_failed)}
            with open(METRICS_FILE, "w") as f:
                json.dump(session_data, f)
    yield _add  # On donne la fonction au test
