import json
import matplotlib.pyplot as plt

if __name__ == '__main__':
    data = {
        'dataset_size': 1024*1024,
        'cpu_original': 8.4,
        'cpu_optimized': 4.1,
        'gpu': 0.9
    }

    labels = ['CPU Original', 'CPU Optimized', 'GPU']
    times = [data['cpu_original'], data['cpu_optimized'], data['gpu']]

    fig, ax = plt.subplots(figsize=(8, 5))
    bars = ax.bar(labels, times, color=['#d62728', '#ff7f0e', '#1f77b4'])

    ax.set_title('Benchmark: CPU vs GPU')
    ax.set_ylabel('Execution time (s)')
    ax.set_xlabel('Execution model')

    for bar in bars:
        height = bar.get_height()
        ax.annotate(f'{height:.2f}s', xy=(bar.get_x() + bar.get_width() / 2, height),
                    xytext=(0, 3), textcoords='offset points', ha='center', va='bottom')

    plt.tight_layout()
    plt.savefig('benchmark_comparison.png')
    print('Saved benchmark_comparison.png')
