import os
import sys
import csv
import tty
import termios
import matplotlib.pyplot as plt

BASE_DIR = "./xn_output"


def get_key():
    """Lee una pulsación de tecla en Linux sin búfer."""
    fd = sys.stdin.fileno()
    old_settings = termios.tcgetattr(fd)
    try:
        tty.setraw(fd)
        data = os.read(fd, 16)
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)

    if not data:
        return ""
    if data in (b"\x1b[A", b"\x1bOA", b"w", b"W", b"k", b"K"):
        return "UP"
    if data in (b"\x1b[B", b"\x1bOB", b"s", b"S", b"j", b"J"):
        return "DOWN"
    if data in (b"\x1b[C", b"\x1bOC", b"\r", b"\n"):
        return "ENTER"
    if data in (b"\x1b[D", b"\x1bOD", b"\x1b", b"\x7f", b"b", b"B"):
        return "BACK"
    if data in (b"q", b"Q", b"\x03"):
        return "QUIT"
    return ""


def clear_screen():
    sys.stdout.write("\033[2J\033[H")
    sys.stdout.flush()


def parse_epoch_value(filename):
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


def load_csv_data(neuron_folder, csv_filename):
    filepath = os.path.join(BASE_DIR, neuron_folder, csv_filename)
    x_vals, real_vals, pred_vals = [], [], []
    with open(filepath, "r", newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            x_vals.append(float(row["x"]))
            real_vals.append(float(row["real"]))
            pred_vals.append(float(row["prediccion"]))
    mse = sum((p - r) ** 2 for p, r in zip(pred_vals, real_vals)) / len(real_vals)
    return x_vals, real_vals, pred_vals, mse


def open_excel_chart(neuron_folder, files, start_idx):
    """Abre una ventana gráfica de alta definición con estética limpia tipo Excel."""
    state = {"idx": start_idx}

    plt.rcParams["toolbar"] = "toolbar2"
    fig, ax = plt.subplots(figsize=(10.5, 6), dpi=110)
    fig.patch.set_facecolor("#FFFFFF")

    def render_current():
        csv_filename = files[state["idx"]]
        x_vals, real_vals, pred_vals, mse = load_csv_data(neuron_folder, csv_filename)

        epoch_val = parse_epoch_value(csv_filename)
        epoch_display = (
            f"{int(epoch_val):,}" if epoch_val != float("inf") and epoch_val.is_integer()
            else csv_filename
        )

        ax.clear()
        ax.set_facecolor("#FFFFFF")

        # Colores clásicos de Excel (Azul #4472C4 y Naranja #ED7D31)
        ax.plot(
            x_vals, real_vals,
            label="Real sin(x)",
            color="#4472C4",
            linewidth=2.4,
            alpha=0.95,
        )
        ax.plot(
            x_vals, pred_vals,
            label="Predicción red neuronal",
            color="#ED7D31",
            linewidth=2.2,
            linestyle="--",
        )

        # Estilo de ejes y cuadrícula tipo Excel
        ax.set_title(
            f"Aproximación de sin(x) — {neuron_folder} Neuronas | {epoch_display} Epochs",
            fontsize=13,
            fontweight="bold",
            color="#262626",
            pad=14,
        )
        ax.set_xlabel("x (radianes)", fontsize=10.5, color="#404040", labelpad=8)
        ax.set_ylabel("y", fontsize=10.5, color="#404040", labelpad=8)

        ax.grid(True, which="major", axis="y", linestyle="-", linewidth=0.7, color="#D9D9D9")
        ax.grid(True, which="major", axis="x", linestyle=":", linewidth=0.5, color="#E8E8E8")
        ax.axhline(0, color="#BFBFBF", linewidth=0.9)
        ax.axvline(0, color="#BFBFBF", linewidth=0.9)

        ax.spines["top"].set_visible(False)
        ax.spines["right"].set_visible(False)
        ax.spines["left"].set_color("#BFBFBF")
        ax.spines["bottom"].set_color("#BFBFBF")
        ax.tick_params(colors="#404040", labelsize=9.5)

        # Leyenda superior centrada estilo Excel
        ax.legend(
            loc="upper center",
            bbox_to_anchor=(0.5, -0.12),
            ncol=2,
            frameon=False,
            fontsize=10,
        )

        # Cuadro informativo con el MSE exacto
        ax.text(
            0.02, 0.96,
            f"Neuronas (H): {neuron_folder}\nEpochs: {epoch_display}\nMSE: {mse:.8f}",
            transform=ax.transAxes,
            fontsize=9.5,
            verticalalignment="top",
            color="#262626",
            bbox=dict(boxstyle="round,pad=0.45", facecolor="#F8F9FA", edgecolor="#D9D9D9"),
        )

        if fig.canvas.manager is not None:
            fig.canvas.manager.set_window_title(
                f"Neuronas: {neuron_folder} | Epochs: {epoch_display} ({state['idx'] + 1}/{len(files)})"
            )

        fig.tight_layout()
        fig.canvas.draw_idle()

    def on_key_press(event):
        if event.key == "right":
            state["idx"] = (state["idx"] + 1) % len(files)
            render_current()
        elif event.key == "left":
            state["idx"] = (state["idx"] - 1) % len(files)
            render_current()
        elif event.key in ("escape", "q"):
            plt.close(fig)

    fig.canvas.mpl_connect("key_press_event", on_key_press)
    render_current()

    clear_screen()
    print("\033[1;36mGráfico abierto en ventana externa.\033[0m")
    print("\033[90mControles dentro de la ventana:\033[0m")
    print("  • Flechas Izquierda / Derecha: cambiar de epoch sin cerrar la ventana")
    print("  • Barra inferior: hacer zoom, mover o guardar como PNG")
    print("  • Esc / q / cerrar ventana: volver al menú\n")
    plt.show()
    return state["idx"]


def main():
    neuron_idx = 0

    while True:
        neurons = get_neuron_folders()
        if not neurons:
            print(f"No se encontraron carpetas en '{BASE_DIR}'. Ejecuta primero el programa en C.")
            return

        neuron_idx = min(neuron_idx, len(neurons) - 1)
        neuron_labels = [
            f"{n} neurons  ({len(get_epoch_files(n))} runs)" for n in neurons
        ]

        draw_menu(
            title="xn_output Explorer — Selecciona Neuronas (H)",
            subtitle=f"Directorio: {os.path.abspath(BASE_DIR)}",
            items=neuron_labels,
            selected_idx=neuron_idx,
            footer="[↑ / ↓] Navegar   [Enter / →] Abrir carpeta   [q] Salir",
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
                    print(f"No hay archivos CSV en {BASE_DIR}/{selected_neuron}. Pulsa una tecla...")
                    get_key()
                    break

                epoch_idx = min(epoch_idx, len(files) - 1)
                epoch_labels = [format_epoch_label(f) for f in files]

                draw_menu(
                    title=f"Neurons: {selected_neuron} — Selecciona Epochs",
                    subtitle=f"Directorio: {os.path.abspath(os.path.join(BASE_DIR, selected_neuron))}",
                    items=epoch_labels,
                    selected_idx=epoch_idx,
                    footer="[↑ / ↓] Navegar   [Enter / →] Abrir gráfico Excel   [← / b] Volver   [q] Salir",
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
                    epoch_idx = open_excel_chart(selected_neuron, files, epoch_idx)


if __name__ == "__main__":
    main()