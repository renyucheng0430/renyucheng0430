# 童话神域 - 龟兔赛跑副本 Godot 4.7 运行崩溃修复

## 问题
`main.tscn` 解析错误（Parse Error at line 126），导致运行时闪退。

## 根因
`PackedVector2Array` 在 tscn 文件中使用了 GDScript 语法 `PackedVector2Array(Vector2(x1,y1), Vector2(x2,y2))`，但 Godot 资源文本格式要求扁平浮点数：`PackedVector2Array(x1, y1, x2, y2, ...)`。

## 修复
- `RaceTrack.points`: `PackedVector2Array(Vector2(50,360), Vector2(1250,360))` → `PackedVector2Array(50, 360, 1250, 360)`
- `HiddenPath.points`: `PackedVector2Array(Vector2(400,360), Vector2(700,280), Vector2(1000,300), Vector2(1200,360))` → `PackedVector2Array(400, 360, 700, 280, 1000, 300, 1200, 360)`

## 验证
Godot 4.7 headless 模式加载并运行 3 秒，stdout 显示所有 `_ready()` 正常执行，stderr 无任何错误。

## 完整修复集（本次会话）
1. **load_steps 计数修正**（上一轮修复）
2. **PackedVector2Array 序列化格式修正**（本轮核心修复）
3. 中文字符→英文规避编码问题（上一轮修复）
