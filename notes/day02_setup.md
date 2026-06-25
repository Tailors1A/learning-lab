# Day 02 Linux 环境配置记录

## 已完成

- 安装 WSL2
- 安装 Ubuntu-24.04 到 F 盘
- 创建 Linux 用户 hcp12
- 安装 build-essential、gdb、cmake、git、vim、tree、curl、wget
- 成功运行 gcc、g++、cmake、git、gdb
- 创建 ~/workspace 学习目录

## 今日遇到的问题

1. WSL 启动后默认进入 /mnt/c/Windows/system32
   - 解决：执行 cd ~ 回到 /home/hcp12

2. 安装工具时把 wget 输成 wge
   - 解决：重新执行 sudo apt install -y build-essential gdb cmake git vim tree curl wget

## 今日结论

以后所有学习代码统一放在 ~/workspace，不放在 /mnt/c 或 /mnt/f。
