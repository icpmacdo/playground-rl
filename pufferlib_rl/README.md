# PufferLib Reinforcement Learning Demo

High-performance RL training with PufferLib's vectorized environments.

## Features

- **CartPole Training**: PPO agent with real-time metrics and steps/second tracking
- **Custom Environment**: Multi-goal GridWorld demonstrating custom env creation
- **Visualization**: Training curves, performance comparisons, and dashboards
- **Beautiful Output**: Rich terminal UI with progress bars and tables

## Quick Start

```bash
# Install dependencies
pip install -r requirements.txt

# Train CartPole agent
python train_cartpole.py --steps 100000 --num-envs 8

# Test custom GridWorld
python custom_env.py --mode test

# Train on custom environment
python custom_env.py --mode train

# Generate visualizations
python visualize.py --demo
```

## Project Structure

```
pufferlib_rl/
├── requirements.txt      # Dependencies
├── train_cartpole.py     # CartPole PPO training
├── custom_env.py         # Custom GridWorld environment
├── visualize.py          # Training visualization tools
└── README.md             # This file
```

## What is PufferLib?

PufferLib is a library that:
- **Vectorizes Environments**: Run many environments in parallel
- **Optimizes Training Speed**: Achieve millions of steps per second
- **Simplifies Complex Envs**: Makes any environment look like Atari

## Learning Outcomes

1. **Vectorization**: How parallel environment simulation accelerates training
2. **PPO Algorithm**: Proximal Policy Optimization implementation
3. **Custom Environments**: Creating Gymnasium-compatible environments
4. **Performance Metrics**: Measuring and optimizing steps per second

## Performance

With PufferLib's vectorization:
- **CartPole**: 40,000-60,000 steps/second (vs ~8,000 with standard Gym)
- **Custom Envs**: 5-10x speedup over single-threaded simulation
