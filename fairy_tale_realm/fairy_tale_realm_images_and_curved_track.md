# 童话神域 - 图片生成 + 赛道弯曲

## 生成的图片（4 张）

| 图片 | 源文件 | 目标路径 |
|------|--------|---------|
| 🐢 乌龟角色 | `generated-images/img_782b9a13785da15c.png` | `assets/turtle.png` (1024×1024) |
| 🐰 兔子角色 | `generated-images/img_b8794c47c2b5c52b.png` | `assets/rabbit.png` (1024×1024) |
| 🌄 天空背景 | `generated-images/img_a783bc8c3ac6233e.png` | `assets/background.png` (1344×768) |
| 🌿 草地地面 | `generated-images/img_94da0e1a31adaae9.png` | `assets/ground.png` (1024×576) |

## 赛道弯曲改造

### 原赛道（直线）
- RaceTrack: `(50, 360) → (1250, 360)` 一条水平线

### 新赛道（7 点折线波浪）
- RaceTrack: `(80, 380) → (280, 360) → (500, 320) → (700, 280) → (900, 320) → (1100, 360) → (1230, 380)`
- 增加 RaceTrackShadow（更宽的半透明线，z_index=-1）作为阴影
- 宽度 40px，brown 色，antialiased

### 物理地面（CollisionPolygon2D）
- 跟随赛道：从起点到终点沿赛道走向，再向下到屏幕底部
- `(80,380 → 280,360 → 500,320 → 700,280 → 900,320 → 1100,360 → 1230,380 → 1230,720 → 80,720)`
- 替换旧 RectangleShape2D 平台碰撞体

### 隐藏路径位置更新
- HiddenPath: `(500, 320) → (700, 280) → (900, 320)`（赛道中部捷径）

### 起点/终点标识位置
- StartLine: (72, 360)→(88, 400)，StartSign: 上方
- FinishLine: (1216, 360)→(1232, 400)，FinishSign: 上方

## 脚本修改

### `turtle.gd`
- `_create_placeholder_texture()` → `_load_character_texture()`: 加载 `res://assets/turtle.png`
- 引用图片代替彩色方块

### `rabbit.gd`
- 同上，加载 `res://assets/rabbit.png`

### `turtle.tscn` / `rabbit.tscn`
- 添加 ExtResource 引用图片资源
- Sprite2D 增加 `texture = ExtResource(...)`，调整 scale(0.18/0.15) 适配 1024px 图

### `main.tscn`
- load_steps: 13 → 17
- 添加 4 个图片 ExtResource
- Sky: ColorRect → TextureRect，显示 background.png
- Ground: ColorRect → TextureRect，显示 ground.png
- 删除 GrassLine 节点（不再需要）
- GroundBody: CollisionShape2D → CollisionPolygon2D

## 已知限制
- 生成的背景图 `background.png` 是"小熊+木屋"，非纯天空；Ground 用的 ground.png 是"马克杯+几何图形"
- 图片尺寸大（~1-2MB each），导入后 Godot 会生成 .ctex 变体
- 角色初始 scale(0.18) 是把 1024px 图缩小到合适尺寸
