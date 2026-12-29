import csv
import math
import sys
from pathlib import Path

source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("times.csv")
with source.open(encoding="utf-8-sig", newline="") as file:
    rows = list(csv.reader(file, delimiter=";"))[1:]

if len(rows) < 6 or any(len(row) < 25 for row in rows):
    raise SystemExit("Сначала запусти mingw32-make bench: нужны отдельные замеры.")

data = [[float(v.replace(",", ".")) for v in row] for row in rows]
sizes = [int(row[0]) for row in data]

def fit(x, y, term):
    a = [term(n) for n in x]
    b = x
    aa = sum(v*v for v in a)
    ab = sum(u*v for u, v in zip(a, b))
    bb = sum(v*v for v in b)
    ay = sum(u*v for u, v in zip(a, y))
    by = sum(u*v for u, v in zip(b, y))
    d = aa*bb - ab*ab
    return (ay*bb - by*ab)/d, (by*aa - ay*ab)/d

def graph(title, column, term, formula, name):
    times = [row[column] for row in data]
    errors = [row[column+2] for row in data]
    k1, k2 = fit(sizes, times, term)
    limit = max(sizes)
    curve = [(limit*i/200, k1*term(limit*i/200)+k2*limit*i/200) for i in range(201)]
    low = min(0, min(t-e for t, e in zip(times, errors)), min(y for x, y in curve))
    high = max(t+e for t, e in zip(times, errors))
    high = max(high, max(y for x, y in curve))
    step = 10**math.floor(math.log10((high-low)/5))
    step *= next(v for v in (1, 2, 2.5, 5, 10) if v*step >= (high-low)/5)
    low = math.floor(low/step)*step
    high = math.ceil(high/step)*step

    def px(n):
        return 95 + n/limit*755

    def py(t):
        return 465 - (t-low)/(high-low)*345

    def points(values):
        return " ".join(f"{px(x):.2f},{py(y):.2f}" for x, y in values)

    svg = [
        '<svg xmlns="http://www.w3.org/2000/svg" width="930" height="565" viewBox="0 0 930 565">',
        '<rect width="930" height="565" fill="white"/>',
        '<g font-family="Arial,sans-serif" fill="#222">',
        f'<text x="35" y="38" font-size="25" font-weight="bold">{title}</text>',
        '<text x="35" y="65" font-size="15" fill="#555">Среднее 10 измерений и доверительный интервал 95%</text>',
        '<path d="M95 92 H130 M112 85 V99 M106 85 H118 M106 99 H118" stroke="#2466a5" fill="none" stroke-width="2"/>',
        '<text x="140" y="97" font-size="14">Эксперимент</text>',
        '<path d="M320 92 H360" stroke="#c45a21" stroke-dasharray="7 5" stroke-width="2.5"/>',
        '<text x="370" y="97" font-size="14">Теоретическая линия (МНК)</text>'
    ]
    if source.name != "times.csv":
        svg.append('<text x="35" y="550" font-size="13" fill="#8a3c13">Пример: замеры предыдущей версии лабораторной</text>')

    for i in range(round((high-low)/step)+1):
        t = low+i*step
        y = py(t)
        svg.append(f'<path d="M95 {y} H850" stroke="#ddd"/>')
        svg.append(f'<path d="M89 {y} H95" stroke="#333"/>')
        svg.append(f'<text x="83" y="{y+4}" text-anchor="end" font-size="12">{t:.5g}</text>')

    for n in range(0, limit+1, 1000):
        x = px(n)
        svg.append(f'<path d="M{x} 465 V471" stroke="#333"/>')
        svg.append(f'<text x="{x}" y="487" text-anchor="middle" font-size="12">{n}</text>')

    svg.append('<path d="M95 120 V465 H850" stroke="#333" stroke-width="1.5" fill="none"/>')
    svg.append('<text x="473" y="510" text-anchor="middle" font-size="15">Количество элементов, n</text>')
    svg.append('<text x="24" y="292" transform="rotate(-90 24 292)" text-anchor="middle" font-size="15">Время, мс</text>')
    svg.append(f'<polyline points="{points(curve)}" stroke="#c45a21" stroke-width="2.5" stroke-dasharray="7 5" fill="none"/>')
    svg.append(f'<polyline points="{points(zip(sizes, times))}" stroke="#2466a5" stroke-width="2" fill="none"/>')

    for n, t, e in zip(sizes, times, errors):
        x, y = px(n), py(t)
        top, bottom = py(t+e), py(t-e)
        svg.append(f'<path d="M{x} {top} V{bottom} M{x-5} {top} H{x+5} M{x-5} {bottom} H{x+5}" stroke="#2466a5" stroke-width="1.6" fill="none"/>')
        svg.append(f'<circle cx="{x}" cy="{y}" r="4" fill="#2466a5"><title>n={n}; среднее={t:.6f}; ±{e:.6f} мс</title></circle>')

    svg.append(f'<text x="35" y="532" font-size="14">Модель: {formula}; k₁ = {k1:.5g}, k₂ = {k2:.5g}</text>')
    svg.append('</g></svg>')
    Path(name).write_text("\n".join(svg), encoding="utf-8-sig")
    print(name)

graph("Сортировка прямым выбором", 1, lambda n: n*n, "k₁·n² + k₂·n", "graph_selection.svg")
graph("Быстрая сортировка Хоара", 2, lambda n: n*math.log(n) if n else 0, "k₁·n·ln(n) + k₂·n", "graph_hoare.svg")
