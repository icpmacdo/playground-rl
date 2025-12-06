#!/usr/bin/env python3
"""
Training Visualization and Comparison Tools

Generates visualizations for:
- Episode returns over time
- Steps per second comparison
- Multi-run comparisons
"""

import argparse
import json
import numpy as np
import matplotlib.pyplot as plt
from pathlib import Path
from rich.console import Console
from rich.panel import Panel

console = Console()


def load_training_data(filepath: str) -> dict:
    """Load training data from JSON file."""
    with open(filepath, 'r') as f:
        return json.load(f)


def generate_demo_data():
    """Generate demo training data for visualization."""
    np.random.seed(42)
    
    # Simulated training curves
    num_episodes = 500
    
    # CartPole learning curve (eventually solves at ~500 reward)
    base = np.linspace(0, 450, num_episodes)
    noise = np.random.randn(num_episodes) * 30
    cartpole_returns = np.clip(base + noise, 0, 500)
    
    # GridWorld learning curve (slower start, caps at ~50)
    base = 50 * (1 - np.exp(-np.arange(num_episodes) / 100))
    noise = np.random.randn(num_episodes) * 5
    gridworld_returns = np.clip(base + noise, -10, 60)
    
    # SPS comparison
    pufferlib_sps = [45000 + np.random.randn() * 2000 for _ in range(100)]
    gym_sps = [8000 + np.random.randn() * 500 for _ in range(100)]
    
    return {
        'cartpole': cartpole_returns,
        'gridworld': gridworld_returns,
        'pufferlib_sps': pufferlib_sps,
        'gym_sps': gym_sps
    }


def plot_learning_curves(data: dict, save_path: str = "learning_curves.png"):
    """Plot learning curves for different environments."""
    fig, axes = plt.subplots(1, 2, figsize=(14, 5))
    fig.suptitle('PufferLib Training Results', fontsize=14, fontweight='bold')
    
    # CartPole
    ax = axes[0]
    episodes = np.arange(len(data['cartpole']))
    ax.plot(episodes, data['cartpole'], alpha=0.3, color='#2196F3', label='Episode Return')
    
    # Moving average
    window = 50
    ma = np.convolve(data['cartpole'], np.ones(window)/window, mode='valid')
    ax.plot(np.arange(window-1, len(data['cartpole'])), ma, 
            color='#1565C0', linewidth=2, label=f'Moving Avg ({window})')
    
    ax.axhline(y=475, color='#4CAF50', linestyle='--', alpha=0.7, label='Solved (475)')
    ax.set_xlabel('Episode')
    ax.set_ylabel('Return')
    ax.set_title('CartPole-v1')
    ax.legend()
    ax.grid(True, alpha=0.3)
    ax.set_ylim(0, 520)
    
    # GridWorld
    ax = axes[1]
    episodes = np.arange(len(data['gridworld']))
    ax.plot(episodes, data['gridworld'], alpha=0.3, color='#FF9800', label='Episode Return')
    
    ma = np.convolve(data['gridworld'], np.ones(window)/window, mode='valid')
    ax.plot(np.arange(window-1, len(data['gridworld'])), ma,
            color='#E65100', linewidth=2, label=f'Moving Avg ({window})')
    
    ax.set_xlabel('Episode')
    ax.set_ylabel('Return')
    ax.set_title('Custom GridWorld')
    ax.legend()
    ax.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig(save_path, dpi=150, bbox_inches='tight')
    console.print(f"[green]✓[/] Saved learning curves to [cyan]{save_path}[/]")
    
    return fig


def plot_performance_comparison(data: dict, save_path: str = "performance_comparison.png"):
    """Plot SPS comparison between PufferLib and standard Gym."""
    fig, axes = plt.subplots(1, 2, figsize=(12, 4))
    fig.suptitle('Performance Comparison: PufferLib vs Standard Gym', 
                 fontsize=14, fontweight='bold')
    
    # Time series
    ax = axes[0]
    updates = np.arange(len(data['pufferlib_sps']))
    ax.plot(updates, data['pufferlib_sps'], color='#2196F3', 
            linewidth=2, label='PufferLib (Vectorized)')
    ax.plot(updates, data['gym_sps'], color='#FF5722',
            linewidth=2, label='Standard Gym')
    ax.fill_between(updates, data['pufferlib_sps'], alpha=0.2, color='#2196F3')
    ax.fill_between(updates, data['gym_sps'], alpha=0.2, color='#FF5722')
    ax.set_xlabel('Training Update')
    ax.set_ylabel('Steps Per Second')
    ax.set_title('Training Speed Over Time')
    ax.legend()
    ax.grid(True, alpha=0.3)
    
    # Bar comparison
    ax = axes[1]
    avg_puffer = np.mean(data['pufferlib_sps'])
    avg_gym = np.mean(data['gym_sps'])
    speedup = avg_puffer / avg_gym
    
    bars = ax.bar(['PufferLib', 'Standard Gym'], [avg_puffer, avg_gym],
                  color=['#2196F3', '#FF5722'], edgecolor='white', linewidth=2)
    
    # Add value labels
    ax.bar_label(bars, labels=[f'{avg_puffer:,.0f}', f'{avg_gym:,.0f}'],
                 padding=3, fontsize=12, fontweight='bold')
    
    ax.set_ylabel('Average Steps Per Second')
    ax.set_title(f'Average Performance ({speedup:.1f}x Speedup)')
    ax.grid(True, alpha=0.3, axis='y')
    
    # Add speedup annotation
    ax.annotate(f'🚀 {speedup:.1f}x faster!',
                xy=(0.5, avg_puffer * 0.8),
                fontsize=14, fontweight='bold', color='#1565C0',
                ha='center')
    
    plt.tight_layout()
    plt.savefig(save_path, dpi=150, bbox_inches='tight')
    console.print(f"[green]✓[/] Saved performance comparison to [cyan]{save_path}[/]")
    
    return fig


def plot_combined_dashboard(data: dict, save_path: str = "training_dashboard.png"):
    """Create a comprehensive training dashboard."""
    fig = plt.figure(figsize=(16, 10))
    fig.suptitle('🐡 PufferLib Training Dashboard', fontsize=16, fontweight='bold', y=0.98)
    
    gs = fig.add_gridspec(2, 3, hspace=0.3, wspace=0.3)
    
    # 1. CartPole Learning Curve (top-left)
    ax1 = fig.add_subplot(gs[0, 0])
    episodes = np.arange(len(data['cartpole']))
    ax1.plot(episodes, data['cartpole'], alpha=0.3, color='#2196F3')
    window = 50
    ma = np.convolve(data['cartpole'], np.ones(window)/window, mode='valid')
    ax1.plot(np.arange(window-1, len(data['cartpole'])), ma, color='#1565C0', linewidth=2)
    ax1.axhline(y=475, color='#4CAF50', linestyle='--', alpha=0.7)
    ax1.set_title('CartPole Learning Curve')
    ax1.set_xlabel('Episode')
    ax1.set_ylabel('Return')
    ax1.grid(True, alpha=0.3)
    
    # 2. GridWorld Learning Curve (top-middle)
    ax2 = fig.add_subplot(gs[0, 1])
    episodes = np.arange(len(data['gridworld']))
    ax2.plot(episodes, data['gridworld'], alpha=0.3, color='#FF9800')
    ma = np.convolve(data['gridworld'], np.ones(window)/window, mode='valid')
    ax2.plot(np.arange(window-1, len(data['gridworld'])), ma, color='#E65100', linewidth=2)
    ax2.set_title('GridWorld Learning Curve')
    ax2.set_xlabel('Episode')
    ax2.set_ylabel('Return')
    ax2.grid(True, alpha=0.3)
    
    # 3. SPS Comparison (top-right)
    ax3 = fig.add_subplot(gs[0, 2])
    avg_puffer = np.mean(data['pufferlib_sps'])
    avg_gym = np.mean(data['gym_sps'])
    bars = ax3.bar(['PufferLib', 'Gym'], [avg_puffer, avg_gym],
                   color=['#2196F3', '#FF5722'])
    ax3.bar_label(bars, labels=[f'{avg_puffer:,.0f}', f'{avg_gym:,.0f}'], padding=3)
    ax3.set_title(f'SPS Comparison ({avg_puffer/avg_gym:.1f}x)')
    ax3.set_ylabel('Steps/Second')
    ax3.grid(True, alpha=0.3, axis='y')
    
    # 4. Return Distribution (bottom-left)
    ax4 = fig.add_subplot(gs[1, 0])
    ax4.hist(data['cartpole'], bins=30, alpha=0.7, color='#2196F3', 
             edgecolor='white', label='CartPole')
    ax4.hist(data['gridworld'], bins=30, alpha=0.7, color='#FF9800',
             edgecolor='white', label='GridWorld')
    ax4.set_title('Return Distribution')
    ax4.set_xlabel('Episode Return')
    ax4.set_ylabel('Frequency')
    ax4.legend()
    ax4.grid(True, alpha=0.3)
    
    # 5. SPS Over Time (bottom-middle + right)
    ax5 = fig.add_subplot(gs[1, 1:])
    updates = np.arange(len(data['pufferlib_sps']))
    ax5.plot(updates, data['pufferlib_sps'], color='#2196F3', linewidth=2, 
             label='PufferLib')
    ax5.plot(updates, data['gym_sps'], color='#FF5722', linewidth=2,
             label='Standard Gym')
    ax5.fill_between(updates, data['pufferlib_sps'], alpha=0.2, color='#2196F3')
    ax5.fill_between(updates, data['gym_sps'], alpha=0.2, color='#FF5722')
    ax5.set_title('Training Speed Over Time')
    ax5.set_xlabel('Training Update')
    ax5.set_ylabel('Steps Per Second')
    ax5.legend()
    ax5.grid(True, alpha=0.3)
    
    plt.savefig(save_path, dpi=150, bbox_inches='tight', facecolor='white')
    console.print(f"[green]✓[/] Saved dashboard to [cyan]{save_path}[/]")
    
    return fig


def main():
    parser = argparse.ArgumentParser(description="Training Visualization Tools")
    parser.add_argument("--data", type=str, help="Path to training data JSON")
    parser.add_argument("--output-dir", type=str, default=".", 
                        help="Output directory for plots")
    parser.add_argument("--demo", action="store_true",
                        help="Generate demo visualizations with synthetic data")
    args = parser.parse_args()
    
    console.print(Panel.fit(
        "[bold cyan]PufferLib Training Visualization[/]\n"
        "Generating training curves and performance comparisons",
        border_style="cyan"
    ))
    
    output_dir = Path(args.output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)
    
    if args.data:
        data = load_training_data(args.data)
    elif args.demo:
        console.print("[yellow]Using synthetic demo data[/]")
        data = generate_demo_data()
    else:
        console.print("[yellow]No data provided. Generating demo visualizations...[/]")
        data = generate_demo_data()
    
    # Generate all visualizations
    plot_learning_curves(data, str(output_dir / "learning_curves.png"))
    plot_performance_comparison(data, str(output_dir / "performance_comparison.png"))
    plot_combined_dashboard(data, str(output_dir / "training_dashboard.png"))
    
    console.print("\n[bold green]✓ All visualizations generated![/]")
    console.print(f"[dim]Output directory: {output_dir.absolute()}[/]")


if __name__ == "__main__":
    main()
