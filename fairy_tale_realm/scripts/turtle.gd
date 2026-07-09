## turtle.gd - 乌龟（玩家操控角色）| Godot 4.7
extends CharacterBody2D

# ---------- 移动参数 ----------
const WALK_SPEED := 120.0
const FOCUS_SPEED := 50.0
const RACE_SPEED := 20.0
const RACE_SPRINT_SPEED := 120.0
const JUMP_VELOCITY := -350.0
const GRAVITY := 800.0

# ---------- 状态 ----------
enum TurtleState { IDLE, WALKING, FOCUSING, TALKING, RACING, PAUSED }
var current_state: TurtleState = TurtleState.IDLE:
	set = _set_state
var facing_right := true
var is_racing := false
var 四肢肌肉发达 := false
var discovered_shortcut := false

# ---------- 节点引用 ----------
@onready var sprite: Sprite2D = $Sprite2D
@onready var anim_player: AnimationPlayer = $AnimationPlayer
@onready var thought_bubble: Control = $ThoughtBubble
@onready var thought_label: Label = $ThoughtBubble/ThoughtLabel
@onready var muscle_indicator: Sprite2D = $MuscleIndicator
@onready var state_badge: Label = $StateBadge

var game_manager: Node

# ============================================================
# Lifecycle
# ============================================================
func _ready() -> void:
	game_manager = get_node("/root/GameManager")
	add_to_group("player_controlled")
	thought_bubble.visible = false
	muscle_indicator.visible = false
	state_badge.text = "乌龟"
	_load_character_texture()
	game_manager.game_state_changed.connect(_on_game_state_changed)
	print("[乌龟] 我是一只乌龟！我四肢的肌肉...其实非常发达！")

func _physics_process(delta: float) -> void:
	# 暂停/对话状态不处理移动
	if current_state == TurtleState.PAUSED or current_state == TurtleState.TALKING:
		velocity.x = move_toward(velocity.x, 0, WALK_SPEED)
		move_and_slide()
		return

	# 重力
	if not is_on_floor():
		velocity.y += GRAVITY * delta

	# 比赛中
	if is_racing:
		_handle_race_physics()
		move_and_slide()
		_update_animation()
		_update_state_display()
		return

	# 自由移动
	var input_dir := Input.get_axis("move_left", "move_right")
	var current_speed := WALK_SPEED
	match current_state:
		TurtleState.FOCUSING: current_speed = FOCUS_SPEED

	if input_dir:
		velocity.x = input_dir * current_speed
		facing_right = (input_dir > 0)
		if current_state != TurtleState.FOCUSING:
			current_state = TurtleState.WALKING
	else:
		velocity.x = move_toward(velocity.x, 0, current_speed)
		if current_state == TurtleState.WALKING:
			current_state = TurtleState.IDLE

	sprite.flip_h = not facing_right
	_update_animation()
	move_and_slide()
	_update_state_display()
	_check_nearby_interactables()

func _handle_race_physics() -> void:
	# 比赛中：按住 W/Up 加速冲刺，松开则龟速
	var sprint := Input.is_action_pressed("ui_up")
	var speed = RACE_SPRINT_SPEED if sprint else RACE_SPEED
	
	# 如果发现了隐藏捷径，在特定位置启用
	if discovered_shortcut and global_position.x > 350 and global_position.x < 750:
		# 走捷径（上坡隐蔽路线）
		if global_position.y > 260:
			velocity.y = -200
		velocity.x = speed * 1.5
	else:
		velocity.x = speed if not sprint else speed
	
	# 奔跑时肌肉闪烁
	if 四肢肌肉发达 and sprint:
		var t = Time.get_ticks_msec() / 1000.0
		muscle_indicator.modulate.a = 0.5 + 0.5 * sin(t * 6.0)
	
	# 挡住屏幕边界
	if global_position.x > 1250:
		global_position.x = 1250

# ============================================================
# 输入处理
# ============================================================
func _unhandled_input(event: InputEvent) -> void:
	if game_manager.current_state != GameManager.GameState.PLAYING and \
	   game_manager.current_state != GameManager.GameState.ANALYZING:
		return
	
	if event.is_action_pressed("analyze"):
		_toggle_focus()
	
	if event.is_action_pressed("interact"):
		_try_interact()
	
	if event.is_action_pressed("ui_cancel"):
		_toggle_pause()

func _toggle_focus() -> void:
	if current_state == TurtleState.FOCUSING:
		current_state = TurtleState.IDLE
		_set_game_state(GameManager.GameState.PLAYING)
		print("[乌龟] 结束专注观察")
	else:
		current_state = TurtleState.FOCUSING
		_set_game_state(GameManager.GameState.ANALYZING)
		print("[乌龟] 你开始集中精神，仔细观察周围...")

func _try_interact() -> void:
	var interactables = get_tree().get_nodes_in_group("interactable")
	var nearest: Node = null
	var min_dist := INF
	for obj in interactables:
		if not obj.has_method("interact"):
			continue
		var dist = global_position.distance_to(obj.global_position)
		if dist < 80.0 and dist < min_dist:
			min_dist = dist
			nearest = obj
	if nearest:
		nearest.interact(self)

func _check_nearby_interactables() -> void:
	# 专注模式下检测隐藏路径
	if current_state == TurtleState.FOCUSING:
		var dist_to_shortcut_start := 50.0
		var in_shortcut_zone = global_position.x > 350 and global_position.x < 420
		if in_shortcut_zone:
			state_badge.text = "🔍 发现隐藏路径！"
			state_badge.modulate = Color("#FFEB3B")
			if Input.is_action_just_pressed("interact") and not discovered_shortcut:
				_trigger_secret_reveal()
		else:
			state_badge.text = "🔍 专注中..."
			state_badge.modulate = Color("#4FC3F7")

func _toggle_pause() -> void:
	if current_state == TurtleState.PAUSED:
		current_state = TurtleState.IDLE
		_set_game_state(GameManager.GameState.PLAYING)
	else:
		current_state = TurtleState.PAUSED
		_set_game_state(GameManager.GameState.PAUSED)

# ============================================================
# 动画
# ============================================================
func _update_animation() -> void:
	if anim_player.is_playing():
		return
	match current_state:
		TurtleState.IDLE:
			anim_player.play("idle")
		TurtleState.WALKING:
			anim_player.play("walk")
		TurtleState.RACING:
			if Input.is_action_pressed("ui_up"):
				anim_player.play("walk")
			else:
				anim_player.play("idle")

# ============================================================
# UI 状态显示
# ============================================================
func _update_state_display() -> void:
	var status_text := ""
	match current_state:
		TurtleState.IDLE:
			status_text = "发呆中... | 背包: %d件" % game_manager.player_items.size()
		TurtleState.WALKING:
			status_text = "移动中"
		TurtleState.FOCUSING:
			status_text = "🔍 专注观察中..."
		TurtleState.TALKING:
			status_text = "💬 对话中..."
		TurtleState.RACING:
			if Input.is_action_pressed("ui_up"):
				status_text = "🏁 冲刺中！冲鸭！"
			else:
				status_text = "🏁 比赛中..."
		TurtleState.PAUSED:
			status_text = "⏸️ 已暂停 | ESC 继续"
	state_badge.text = status_text

func _set_state(new_state: TurtleState) -> void:
	current_state = new_state
	_update_animation()

func _on_game_state_changed(state: GameManager.GameState) -> void:
	match state:
		GameManager.GameState.MENU, GameManager.GameState.PLAYING:
			current_state = TurtleState.IDLE
		GameManager.GameState.DIALOGUE:
			current_state = TurtleState.TALKING
		GameManager.GameState.ANALYZING:
			if current_state != TurtleState.FOCUSING:
				current_state = TurtleState.FOCUSING
		GameManager.GameState.RACING:
			current_state = TurtleState.RACING
		GameManager.GameState.PAUSED:
			current_state = TurtleState.PAUSED

func _set_game_state(state: GameManager.GameState) -> void:
	game_manager.current_state = state

# ============================================================
# 隐藏捷径
# ============================================================
func _trigger_secret_reveal() -> void:
	if discovered_shortcut:
		return
	discovered_shortcut = true
	四肢肌肉发达 = true
	muscle_indicator.visible = true
	thought_bubble.visible = true
	thought_label.text = "💪"
	
	game_manager.trigger_turtle_analysis()
	print("[隐藏任务] 🗺️ 隐藏捷径已解锁！按 W/Up 冲刺时自动走捷径！")

func trigger_analysis_check() -> bool:
	if 四肢肌肉发达 or discovered_shortcut:
		return false
	# 从对话触发的分析验证
	四肢肌肉发达 = true
	discovered_shortcut = true
	muscle_indicator.visible = true
	thought_bubble.visible = true
	thought_label.text = "💪"
	state_badge.text = "💪 肌肉模式"
	state_badge.modulate = Color("#FF9800")
	game_manager.trigger_turtle_analysis()
	print("[隐藏任务] 🗺️ 隐藏捷径已解锁！")
	return true

# ============================================================
# 比赛相关
# ============================================================
func start_race() -> void:
	is_racing = true
	current_state = TurtleState.RACING
	global_position = Vector2(100, global_position.y)

func stop_race() -> void:
	is_racing = false
	current_state = TurtleState.IDLE

# ============================================================
# 占位纹理
# ============================================================
func _load_character_texture() -> void:
	if sprite:
		sprite.texture = load("res://assets/turtle.png")
