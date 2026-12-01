import os
import sys
import csv
import tty
import termios
import select
import plotext as plt

BASE_DIR = "./xn_output"


def get_key():
    """Read a single keypress on Linux (supports arrow keys, Enter, Esc, q)."""
    fd = sys.stdin.fileno()
    old_settings = termios.tcgetattr(fd)
    try:
        tty.setraw(fd)
        ch = sys.stdin.read(1)
        if ch == "\x1b":
            # Check if an escape sequence (arrow key) follows
            rlist, _, _ = select.select([sys.stdin], [], [], 0.05)
            if rlist:
                seq = sys.stdin.read(2)
                if seq == "[A":
                    return "UP"
                elif seq == "[B":
                    return "DOWN"
                elif seq == "[C":
                    return "ENTER"
                elif seq == "[D":
                    return "BACK"
            return "BACK"
        elif ch in ("\r", "\n"):
            return "ENTER"
        elif ch in ("q", "Q", "\x03"):
            return "QUIT"
        elif ch in ("b", "B", "\x7f"):
            return "BACK"
        elif ch in ("w", "W", "k", "K"):
            return "UP"
        elif ch in ("s", "S", "j", "J"):
            return "DOWN"
        return ch
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)


def clear_screen():
    os.system("clear")


def parse_epoch_value(filename):
    """Convert '5.000000E+03.csv' -> 5000.0 for numeric sorting and clean display."""
    stem = os.path.splitext(filename)[0]
    try:
        return float(stem)
    except ValueError:
        return float("inf")


def format_epoch_label(filename):
    val = parse_epoch_value(filename)
    if val != float("inf"):
        epochs_str = f"{int(val):,}" if val.is_integer() else f"{val:g}"
        return f"{epochs_str} epochs  ({filename})"
    return filename


def get_neuron_folders():
    if not os.path.isdir(BASE_DIR):
        return []
    folders = [
        d for d in os.listdir(BASE_DIR)
        if os.path.isdir(os.path.join(BASE_DIR, d))
    ]
    folders.sort(key=lambda x: int(x) if x.isdigit() else float("inf"))
    return folders


def get_epoch_files(neuron_folder):
    folder_path = os.path.join(BASE_DIR, neuron_folder)
    files = [
        f for f in os.listdir(folder_path)
        if f.endswith(".csv") and os.path.isfile(os.path.join(folder_path, f))
    ]
    files.sort(key=parse_epoch_value)
    return files


def draw_menu(title, subtitle, items, selected_idx, footer):
    clear_screen()
    print(f"\033[1;36m=== {title} ===\033[0m")
    print(f"\033[90m{subtitle}\033[0m\n")

    for idx, item in enumerate(items):
        if idx == selected_idx:
            print(f"  \033[1;32m> {item}\033[0m")
        else:
            print(f"    {item}")

    print(f"\n\033[90m{footer}\033[0m")


def plot_csv(neuron_folder, csv_filename):
    filepath = os.path.join(BASE_DIR, neuron_folder, csv_filename)
    x_vals, real_vals, pred_vals = [], [], []

    with open(filepath, "r", newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            x_vals.append(float(row["x"]))
            real_vals.append(float(row["real"]))
            pred_vals.append(float(row["prediccion"]))

    mse = sum((p - r) ** 2 for p, r in zip(pred_vals, real_vals)) / len(real_vals)
    epoch_val = parse_epoch_value(csv_filename)
    epoch_display = (
        f"{int(epoch_val):,}" if epoch_val != float("inf") and epoch_val.is_integer()
        else csv_filename
    )

    clear_screen()
    plt.clear_figure()
    plt.plot(x_vals, real_vals, label="Real sin(x)", color="cyan")
    plt.plot(x_vals, pred_vals, label="Prediccion", color="yellow")
    plt.title(f"Neurons: {neuron_folder} | Epochs: {epoch_display} | MSE: {mse:.6f}")
    plt.xlabel("x")
    plt.ylabel("y")
    plt.grid(True, True)
    plt.show()

    print("\033[90m[Enter / Left / b] Back to epochs   [q] Quit\033[0m")
    while True:
        key = get_key()
        if key in ("ENTER", "BACK"):
            return "BACK"
        elif key == "QUIT":
            return "QUIT"


def main():
    neuron_idx = 0

    while True:
        neurons = get_neuron_folders()
        if not neurons:
            print(f"No neuron folders found in '{BASE_DIR}'. Run your C program first.")
            return

        neuron_idx = min(neuron_idx, len(neurons) - 1)
        neuron_labels = [
            f"{n} neurons  ({len(get_epoch_files(n))} runs)" for n in neurons
        ]

        draw_menu(
            title="xn_output Explorer — Select Neurons (H)",
            subtitle=f"Directory: {os.path.abspath(BASE_DIR)}",
            items=neuron_labels,
            selected_idx=neuron_idx,
            footer="[Up/Down] Navigate   [Enter] Open folder   [q] Quit",
        )

        key = get_key()
        if key == "UP":
            neuron_idx = (neuron_idx - 1) % len(neurons)
        elif key == "DOWN":
            neuron_idx = (neuron_idx + 1) % len(neurons)
        elif key == "QUIT":
            clear_screen()
            return
        elif key == "ENTER":
            selected_neuron = neurons[neuron_idx]
            epoch_idx = 0

            while True:
                files = get_epoch_files(selected_neuron)
                if not files:
                    clear_screen()
                    print(f"No CSV files in {BASE_DIR}/{selected_neuron}. Press any key...")
                    get_key()
                    break

                epoch_idx = min(epoch_idx, len(files) - 1)
                epoch_labels = [format_epoch_label(f) for f in files]

                draw_menu(
                    title=f"Neurons: {selected_neuron} — Select Epochs",
                    subtitle=f"Directory: {os.path.abspath(os.path.join(BASE_DIR, selected_neuron))}",
                    items=epoch_labels,
                    selected_idx=epoch_idx,
                    footer="[Up/Down] Navigate   [Enter] Plot graph   [Left/b] Back   [q] Quit",
                )

                sub_key = get_key()
                if sub_key == "UP":
                    epoch_idx = (epoch_idx - 1) % len(files)
                elif sub_key == "DOWN":
                    epoch_idx = (epoch_idx + 1) % len(files)
                elif sub_key == "BACK":
                    break
                elif sub_key == "QUIT":
                    clear_screen()
                    return
                elif sub_key == "ENTER":
                    action = plot_csv(selected_neuron, files[epoch_idx])
                    if action == "QUIT":
                        clear_screen()
                        return


if __name__ == "__main__":
    main()