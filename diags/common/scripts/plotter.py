import matplotlib.pyplot as plt
import sys
from multiprocessing import Process

def read_csv_with_metadata(filename):
    metadata = {}
    series = {}
    current_series = None

    with open(filename, 'r') as file:
        for line in file:
            line = line.strip()
            if line.startswith('# title:'):
                metadata['title'] = line.split(':', 1)[1].strip()
            elif line.startswith('# xlabel:'):
                metadata['xlabel'] = line.split(':', 1)[1].strip()
            elif line.startswith('# ylabel:'):
                metadata['ylabel'] = line.split(':', 1)[1].strip()
            elif line.startswith('# series:'):
                current_series = line.split(':', 1)[1].strip()
                series[current_series] = {'x': [], 'y': []}
            elif current_series:
                xi, yi = line.split(',')
                series[current_series]['x'].append(float(xi))
                series[current_series]['y'].append(float(yi))

    return metadata, series

def show_plot(metadata, series):
    fig, ax = plt.subplots()
    for label, data in series.items():
        ax.plot(data['x'], data['y'], marker='o', label=label)
    ax.set_title(metadata.get('title', 'Plot'))
    ax.set_xlabel(metadata.get('xlabel', 'X-axis'))
    ax.set_ylabel(metadata.get('ylabel', 'Y-axis'))
    ax.grid(True)
    ax.legend()
    plt.show()


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python plot_worker.py <csv_file_path>")
        sys.exit(1)

    csv_file_path = sys.argv[1]
    metadata, series = read_csv_with_metadata(csv_file_path)
    #show_plot(metadata, series)

    # Start the plot in a separate process
    p = Process(target=show_plot, args=(metadata, series))
    p.start()

# Script ends here, plot stays open until user closes it


