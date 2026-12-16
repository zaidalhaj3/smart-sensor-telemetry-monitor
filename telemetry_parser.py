from __future__ import annotations

import csv
import json
from pathlib import Path
from typing import List, Dict, Any


def summarize_telemetry(records: List[Dict[str, str]]) -> Dict[str, Any]:
    temps = [float(r["temperature_c"]) for r in records]
    disps = [float(r["displacement_mm"]) for r in records]
    alerts = sum(1 for r in records if r["status"].strip().upper() == "ALERT")

    return {
        "total_samples": len(records),
        "temperature_stats_c": {
            "min": round(min(temps), 2),
            "max": round(max(temps), 2),
            "avg": round(sum(temps) / len(temps), 2),
        },
        "displacement_stats_mm": {
            "min": round(min(disps), 2),
            "max": round(max(disps), 2),
            "avg": round(sum(disps) / len(disps), 2),
        },
        "alert_count": alerts,
    }


if __name__ == "__main__":
    sample_csv = (
        "timestamp_ms,temperature_c,displacement_mm,status\n"
        "500,26.40,12.10,NORMAL\n"
        "1000,27.10,14.50,NORMAL\n"
        "1500,46.20,18.00,ALERT\n"
    )
    rows = list(csv.DictReader(sample_csv.splitlines()))
    report = summarize_telemetry(rows)
    Path("telemetry_summary.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(json.dumps(report, indent=2))