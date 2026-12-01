import os
import re
import subprocess
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from itertools import product

# === Configuration ===
EXECUTABLE = "./sin.exe"
SOURCE_FILES = ["sin.c"]  # Fallback if EXECUTABLE is not compiled yet

NEURONS_LIST = [2, 4, 8, 16, 32, 64]
EPOCHS_LIST = [5000, 50000, 500000, 5000000]
MAX_WORKERS = os.cpu_count() or 4


def resolve_executable():
    if os.path.isfile(EXECUTABLE) and os.access(EXECUTABLE, os.X_OK):
        return EXECUTABLE

    if os.path.isfile("./sin") and os.access("./sin", os.X_OK):
        return "./sin"

    for src in SOURCE_FILES:
        if os.path.isfile(src):
            print(f"'{EXECUTABLE}' not found. Compiling {src} with -O2...")
            subprocess.run(["gcc", "-O2", src, "-lm", "-ansi", "-pedantic", "-o", EXECUTABLE], check=True)
            return EXECUTABLE

    raise FileNotFoundError(
        f"Could not find '{EXECUTABLE}' or any C source file ({', '.join(SOURCE_FILES)})."
    )


def run_combination(exe_path, neurons, epochs):
    stdin_payload = f"{neurons}\n{epochs}\n"
    t0 = time.perf_counter()
    proc = subprocess.run(
        [exe_path],
        input=stdin_payload,
        text=True,
        capture_output=True,
        check=True,
    )
    elapsed = time.perf_counter() - t0

    match = re.search(r"MSE final:\s*([0-9.eE+-]+)", proc.stdout)
    final_mse = float(match.group(1)) if match else float("nan")
    return neurons, epochs, final_mse, elapsed


def main():
    exe_path = resolve_executable()
    combinations = list(product(NEURONS_LIST, EPOCHS_LIST))
    total = len(combinations)

    print(
        f"Running {total} combinations ({len(NEURONS_LIST)} neuron configs × "
        f"{len(EPOCHS_LIST)} epoch configs) using {MAX_WORKERS} workers...\n"
    )

    results = []
    t_start = time.perf_counter()

    with ThreadPoolExecutor(max_workers=MAX_WORKERS) as executor:
        futures = {
            executor.submit(run_combination, exe_path, h, ep): (h, ep)
            for h, ep in combinations
        }
        for idx, future in enumerate(as_completed(futures), start=1):
            h, ep, mse, elapsed = future.result()
            results.append((h, ep, mse, elapsed))
            print(
                f"[{idx:>{len(str(total))}}/{total}] "
                f"Neurons: {h:<4} | Epochs: {ep:<7} | MSE: {mse:.8f} ({elapsed:.2f}s)"
            )

    total_time = time.perf_counter() - t_start
    results.sort(key=lambda r: (r[0], r[1]))

    print("\n=== Summary Table ===")
    print(f"{'Neurons':>8} | {'Epochs':>10} | {'Final MSE':>16} | {'Time (s)':>8}")
    print("-" * 52)
    for h, ep, mse, elapsed in results:
        print(f"{h:>8} | {ep:>10} | {mse:>16.10f} | {elapsed:>8.2f}")

    best = min(results, key=lambda r: r[2])
    print(
        f"\nCompleted {total} runs in {total_time:.2f}s. "
        f"Best MSE: {best[2]:.10f} (Neurons={best[0]}, Epochs={best[1]})."
    )
    print("Run 'python3 explorer.py' to inspect the generated graphs.")


if __name__ == "__main__":
    main()