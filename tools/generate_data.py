"""
Synthetic daily OHLCV generator using Geometric Brownian Motion
with sector-correlated shocks. Writes one CSV per ticker to data/.
Format: Date,Open,High,Low,Close,Volume

Usage: python tools/generate_data.py
To replace with real data: download from Yahoo Finance (same CSV format),
  remove the 'Adj Close' column, place in data/<TICKER>.csv
"""
import random, math, os, csv
from datetime import date, timedelta

TICKERS = {
    "TECH": ["AAPL", "MSFT", "GOOGL", "META", "NVDA", "TSLA"],
    "FIN":  ["JPM",  "GS",   "BAC",   "WFC",  "C"],
    "HLTH": ["JNJ",  "PFE",  "UNH",   "MRK",  "ABT"],
    "ENRG": ["XOM",  "CVX",  "COP",   "SLB"],
    "IDX":  ["INDEX"],
}
ALL = [(t, s) for s, ts in TICKERS.items() for t in ts]
DAYS         = 500
START        = date(2023, 1, 2)
MU           = 0.0003    # daily drift
SIGMA        = 0.015     # daily individual volatility
SECTOR_FRAC  = 0.45      # fraction of vol from sector factor

os.makedirs("data", exist_ok=True)
random.seed(42)

# Initial prices
prices = {t: round(50 + random.random() * 200, 2) for t, _ in ALL}

# Build trading day list
days_list = []
d = START
while len(days_list) < DAYS:
    if d.weekday() < 5:
        days_list.append(d)
    d += timedelta(1)

# Simulate
rows = {t: [] for t, _ in ALL}
sector_shock = {s: 0.0 for s in TICKERS}

for dt in days_list:
    # Draw sector shocks
    for s in TICKERS:
        sector_shock[s] = random.gauss(0, SIGMA * SECTOR_FRAC)

    for t, s in ALL:
        idio = random.gauss(0, SIGMA * (1 - SECTOR_FRAC))
        z    = idio + sector_shock[s]
        ret  = math.exp(MU + z)
        op   = prices[t]
        cl   = round(op * ret, 2)
        hi   = round(max(op, cl) * (1 + abs(random.gauss(0, 0.003))), 2)
        lo   = round(min(op, cl) * (1 - abs(random.gauss(0, 0.003))), 2)
        vol  = int(random.uniform(500_000, 8_000_000))
        rows[t].append((dt.isoformat(), op, hi, lo, cl, vol))
        prices[t] = cl

# Write CSVs
for t, _ in ALL:
    path = os.path.join("data", f"{t}.csv")
    with open(path, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["Date", "Open", "High", "Low", "Close", "Volume"])
        w.writerows(rows[t])

print(f"Generated {len(ALL)} tickers x {DAYS} days -> data/")
for t, _ in ALL:
    print(f"  {t:<8}: data/{t}.csv")
