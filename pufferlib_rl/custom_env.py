#!/usr/bin/env python3
"""
Custom Grid World Environment for PufferLib

A simple but instructive custom environment to demonstrate:
- How to create Gymnasium-compatible environments
- How PufferLib wraps custom environments
- Multi-objective reward design

The agent navigates a grid to collect goals while avoiding obstacles.
"""

import numpy as np
import gymnasium as gym
from gymnasium import spaces
from rich.console import Console
from rich.panel import Panel
from rich.table import Table
from rich import box
import time

console = Console()


class GridWorldEnv(gym.Env):
    """
    Custom Grid World Environment
    
    The agent must navigate from start to goals while avoiding obstacles.
    Multiple goals can exist, and the agent gets reward for each one collected.
    """
    
    metadata = {"render_modes": ["human", "ansi"], "render_fps": 10}
    
    # Cell types
    EMPTY = 0
    WALL = 1
    GOAL = 2
    AGENT = 3
    DANGER = 4
    
    # Actions
    UP = 0
    DOWN = 1
    LEFT = 2
    RIGHT = 3
    
    def __init__(
        self,
        grid_size: int = 8,
        num_goals: int = 3,
        num_dangers: int = 2,
        max_steps: int = 100,
        render_mode: str = None
    ):
        super().__init__()
        
        self.grid_size = grid_size
        self.num_goals = num_goals
        self.num_dangers = num_dangers
        self.max_steps = max_steps
        self.render_mode = render_mode
        
        # Action space: 4 directions
        self.action_space = spaces.Discrete(4)
        
        # Observation: flattened grid + agent position
        # Grid is one-hot encoded: 5 channels (empty, wall, goal, agent, danger)
        obs_size = grid_size * grid_size * 5 + 2  # grid + agent pos
        self.observation_space = spaces.Box(
            low=0.0, high=1.0, shape=(obs_size,), dtype=np.float32
        )
        
        self.action_names = ["↑ UP", "↓ DOWN", "← LEFT", "→ RIGHT"]
        
        self.reset()
    
    def _generate_grid(self):
        """Generate a random grid with walls, goals, and dangers."""
        grid = np.zeros((self.grid_size, self.grid_size), dtype=np.int32)
        
        # Add border walls
        grid[0, :] = self.WALL
        grid[-1, :] = self.WALL
        grid[:, 0] = self.WALL
        grid[:, -1] = self.WALL
        
        # Add some internal walls
        num_walls = self.grid_size // 2
        for _ in range(num_walls):
            x = np.random.randint(2, self.grid_size - 2)
            y = np.random.randint(2, self.grid_size - 2)
            grid[y, x] = self.WALL
        
        # Place goals
        goals_placed = 0
        while goals_placed < self.num_goals:
            x = np.random.randint(1, self.grid_size - 1)
            y = np.random.randint(1, self.grid_size - 1)
            if grid[y, x] == self.EMPTY:
                grid[y, x] = self.GOAL
                goals_placed += 1
        
        # Place dangers
        dangers_placed = 0
        while dangers_placed < self.num_dangers:
            x = np.random.randint(1, self.grid_size - 1)
            y = np.random.randint(1, self.grid_size - 1)
            if grid[y, x] == self.EMPTY:
                grid[y, x] = self.DANGER
                dangers_placed += 1
        
        # Place agent at random empty position
        while True:
            x = np.random.randint(1, self.grid_size - 1)
            y = np.random.randint(1, self.grid_size - 1)
            if grid[y, x] == self.EMPTY:
                self.agent_pos = np.array([y, x])
                break
        
        return grid
    
    def _get_obs(self):
        """Get flattened observation."""
        # One-hot encode the grid
        one_hot = np.zeros((5, self.grid_size, self.grid_size), dtype=np.float32)
        for cell_type in range(5):
            one_hot[cell_type] = (self.grid == cell_type).astype(np.float32)
        
        # Mark agent position
        one_hot[self.AGENT, self.agent_pos[0], self.agent_pos[1]] = 1.0
        
        # Flatten and add normalized agent position
        flat_grid = one_hot.flatten()
        normalized_pos = self.agent_pos / (self.grid_size - 1)
        
        return np.concatenate([flat_grid, normalized_pos]).astype(np.float32)
    
    def reset(self, seed=None, options=None):
        super().reset(seed=seed)
        
        self.grid = self._generate_grid()
        self.steps = 0
        self.goals_collected = 0
        self.total_reward = 0
        
        return self._get_obs(), {}
    
    def step(self, action):
        self.steps += 1
        
        # Calculate new position
        dy, dx = [(-1, 0), (1, 0), (0, -1), (0, 1)][action]
        new_pos = self.agent_pos + np.array([dy, dx])
        
        reward = -0.01  # Small step penalty to encourage efficiency
        terminated = False
        truncated = False
        
        # Check bounds and walls
        if (0 <= new_pos[0] < self.grid_size and 
            0 <= new_pos[1] < self.grid_size and
            self.grid[new_pos[0], new_pos[1]] != self.WALL):
            
            cell = self.grid[new_pos[0], new_pos[1]]
            
            if cell == self.GOAL:
                reward = 10.0
                self.goals_collected += 1
                self.grid[new_pos[0], new_pos[1]] = self.EMPTY
                
                # Check if all goals collected
                if self.goals_collected >= self.num_goals:
                    reward += 50.0  # Bonus for completing all goals
                    terminated = True
            
            elif cell == self.DANGER:
                reward = -5.0
                terminated = True
            
            self.agent_pos = new_pos
        else:
            reward = -0.1  # Penalty for hitting wall
        
        # Check max steps
        if self.steps >= self.max_steps:
            truncated = True
        
        self.total_reward += reward
        
        if self.render_mode == "human":
            self.render()
        
        return self._get_obs(), reward, terminated, truncated, {
            "goals_collected": self.goals_collected,
            "steps": self.steps
        }
    
    def render(self):
        """Render the grid to console."""
        symbols = {
            self.EMPTY: "  ",
            self.WALL: "██",
            self.GOAL: "🎯",
            self.DANGER: "💀",
        }
        
        lines = []
        for y in range(self.grid_size):
            row = ""
            for x in range(self.grid_size):
                if self.agent_pos[0] == y and self.agent_pos[1] == x:
                    row += "🤖"
                else:
                    row += symbols.get(self.grid[y, x], "??")
            lines.append(row)
        
        grid_str = "\n".join(lines)
        
        console.clear()
        console.print(Panel(
            f"{grid_str}\n\n"
            f"Steps: {self.steps}/{self.max_steps} | "
            f"Goals: {self.goals_collected}/{self.num_goals} | "
            f"Reward: {self.total_reward:.2f}",
            title="Grid World",
            border_style="cyan"
        ))
        
        time.sleep(0.1)
    
    def close(self):
        pass


def test_environment():
    """Test the custom environment with random actions."""
    console.print(Panel.fit(
        "[bold cyan]Custom Grid World Environment Demo[/]\n"
        "Testing with random agent actions",
        border_style="cyan"
    ))
    
    env = GridWorldEnv(grid_size=8, num_goals=3, num_dangers=2, render_mode="human")
    
    obs, _ = env.reset()
    total_reward = 0
    
    for step in range(50):
        action = env.action_space.sample()
        obs, reward, terminated, truncated, info = env.step(action)
        total_reward += reward
        
        if terminated or truncated:
            console.print(f"\n[yellow]Episode ended at step {step + 1}[/]")
            console.print(f"Goals collected: {info['goals_collected']}")
            console.print(f"Total reward: {total_reward:.2f}")
            break
    
    env.close()


def train_with_pufferlib():
    """Train an agent on the custom environment using PufferLib."""
    try:
        import pufferlib
        import pufferlib.vector
    except ImportError:
        console.print("[red]PufferLib not installed. Run: pip install pufferlib[/]")
        return
    
    import torch
    import torch.nn as nn
    import torch.optim as optim
    from torch.distributions import Categorical
    from rich.progress import Progress, SpinnerColumn, TextColumn, BarColumn
    
    console.print(Panel.fit(
        "[bold cyan]Training Agent on Custom Grid World[/]\n"
        "Using PufferLib vectorization",
        border_style="cyan"
    ))
    
    # Create vectorized environment
    def make_env():
        return GridWorldEnv(grid_size=6, num_goals=2, num_dangers=1)
    
    num_envs = 4
    vec_env = pufferlib.vector.make(
        make_env,
        num_envs=num_envs,
        backend=pufferlib.vector.Serial  # Serial for simplicity
    )
    
    # Simple policy
    obs_dim = vec_env.single_observation_space.shape[0]
    action_dim = vec_env.single_action_space.n
    
    policy = nn.Sequential(
        nn.Linear(obs_dim, 128),
        nn.ReLU(),
        nn.Linear(128, 64),
        nn.ReLU(),
        nn.Linear(64, action_dim)
    )
    
    optimizer = optim.Adam(policy.parameters(), lr=1e-3)
    
    # Training
    episodes = []
    obs, _ = vec_env.reset()
    episode_rewards = np.zeros(num_envs)
    
    num_steps = 50_000
    
    with Progress(
        SpinnerColumn(),
        TextColumn("[progress.description]{task.description}"),
        BarColumn(),
        console=console
    ) as progress:
        task = progress.add_task("[cyan]Training...", total=num_steps)
        
        for step in range(num_steps):
            obs_tensor = torch.tensor(obs, dtype=torch.float32)
            logits = policy(obs_tensor)
            probs = torch.softmax(logits, dim=-1)
            dist = Categorical(probs)
            action = dist.sample()
            
            obs, reward, terminated, truncated, info = vec_env.step(action.numpy())
            done = terminated | truncated
            
            # Simple policy gradient update
            loss = -dist.log_prob(action) * torch.tensor(reward)
            optimizer.zero_grad()
            loss.mean().backward()
            optimizer.step()
            
            episode_rewards += reward
            for i, d in enumerate(done):
                if d:
                    episodes.append(episode_rewards[i])
                    episode_rewards[i] = 0
            
            if step % 1000 == 0:
                avg = np.mean(episodes[-100:]) if episodes else 0
                progress.update(task, advance=1000, 
                              description=f"[cyan]Avg Reward: {avg:.1f}")
    
    vec_env.close()
    
    # Results
    table = Table(title="Training Results", box=box.ROUNDED)
    table.add_column("Metric", style="cyan")
    table.add_column("Value", style="green")
    
    table.add_row("Total Episodes", str(len(episodes)))
    if episodes:
        table.add_row("Final Avg Reward", f"{np.mean(episodes[-100:]):.1f}")
        table.add_row("Best Episode", f"{max(episodes):.1f}")
    
    console.print("\n")
    console.print(table)


def main():
    import argparse
    
    parser = argparse.ArgumentParser(description="Custom Grid World Environment")
    parser.add_argument("--mode", choices=["test", "train"], default="test",
                       help="Mode: 'test' for visual demo, 'train' for PufferLib training")
    args = parser.parse_args()
    
    console.print("\n[bold]🎮 Custom Grid World Environment[/]\n")
    
    if args.mode == "test":
        test_environment()
    else:
        train_with_pufferlib()


if __name__ == "__main__":
    main()
