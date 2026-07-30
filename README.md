# 🐍 Snake Game C++

- 大一時的期末作業

使用 C++ 開發的 Console 貪食蛇遊戲，透過 Windows Console API 實現即時遊戲畫面與鍵盤控制。

本專案加入道具系統、分數計算、關卡提升與速度調整等功能，完成一套完整的遊戲流程。

---

## 🎮 Game Preview

![alt text](image.png)
---

# ✨ Features

## 基本遊戲系統

- 蛇身移動控制
- 食物生成與碰撞判斷
- 分數計算
- 撞牆與撞自身判定
- Game Over 判斷


## 道具系統

| 道具 | 功能 |
|---|---|
| `*` 食物 | 增加 1 分並增加蛇身 |
| `$` 超級錢幣 | 增加 3 分並觸發特殊效果 |
| `!` 地雷 | 碰撞後立即結束遊戲 |


## Level 系統

- 每累積一定分數提升 Level
- Level 提升後增加遊戲速度
- 增加遊戲挑戰性

---

# 🛠️ Technologies

- C++
- STL deque
- Windows Console API
- Visual Studio


---

# 🏗️ Program Architecture

```
Game

├── Snake Management
│   ├── Snake Body
│   ├── Movement
│   └── Collision Detection
│
├── Object System
│   ├── Food
│   ├── Special Item
│   └── Mine
│
├── Game Control
│   ├── Score System
│   ├── Level System
│   └── Speed Adjustment
│
└── Console Rendering
    ├── Frame Drawing
    ├── Cursor Control
    └── Real-time Update
```

---

# 📌 Implementation Details

## Console Rendering

使用 Windows API：

```cpp
SetConsoleCursorPosition()
```

控制 Console 游標位置，實現不重新刷新畫面的即時動畫效果。

---

## Data Structure

使用 STL：

```cpp
deque<Snake>
```

管理蛇身資料。

每次移動時：

1. 後方節點取得前一節位置
2. 更新蛇頭座標
3. 判斷碰撞結果

---

## Input Handling

使用：

```cpp
_kbhit()
_getch()
```

實現非阻塞式鍵盤輸入。

玩家可使用：

```
W : 上
A : 左
S : 下
D : 右
```

控制蛇移動。

---

# 📂 Project Structure

```
Snake-Game-Cpp

│
├── Snake Game.sln
├── Source Files
│   └── main.cpp
│
└── README.md
```

---

# 🚀 Future Improvements

- 跨平台支援 Linux / Mac
- 增加排行榜系統
- 增加存檔功能
- 使用 SFML 建立 GUI 版本

---

# 👤 Author

Michael Doong