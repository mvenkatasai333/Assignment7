import sys

class StatisticsCalculator:
    def __init__(self, values):
        self._values = list(values)
        if not self._values:
            raise ValueError("Provide integers as arguments.")

    def mean(self):
        return sum(self._values) / len(self._values)

    def median(self):
        values = sorted(self._values)
        n = len(values)
        return values[n // 2] if n % 2 else (values[n//2-1] + values[n//2])/2

    def mode(self):
        counts = {}
        for value in self._values:
            counts[value] = counts.get(value, 0) + 1
        best = max(counts.values())
        return sorted(x for x, n in counts.items() if n == best)

if __name__ == "__main__":
    try:
        calc = StatisticsCalculator(map(int, sys.argv[1:]))
        print(f"Mean: {calc.mean():.2f}")
        print(f"Median: {calc.median():.2f}")
        print("Mode: " + ", ".join(map(str, calc.mode())))
    except ValueError as exc:
        print(exc, file=sys.stderr)
        sys.exit(1)
