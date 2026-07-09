## player.gd - 玩家控制器 | Godot 4.7
extends CharacterBody2D

const BASE_SPEED := 120.0
const ANALYZE_SPEED := 50.0
const RACING_SPEED := 80.0
const JUMP_VELOCITY := -350.0
const GRAVITY := 800.0

enum State { IDLE, WALKING, ANALYZING, TALKING, RACING, PAUSED }

var current_state: State = State.IDLE:
	set = _set_state
var current_role := "乌龟的壳"
var facing_right := true

@onready var sprite: Sprite2D = $Sprite2D
@onready var anim_player: AnimationPlayer = $AnimationPlayer
@onready var state_label: Label = $StateLabel
@onready var interaction_prompt: Label = $InteractionPrompt
@onready var analyze_effect: ColorRect = $AnalyzeEffect

var game_manager: Node

func _ready() -> void:
	game_manager = get_node("/root/GameManager")
	interaction_prompt.visible = false
	analyze_effect.visible = false
	game_manager.game_state_changed.connect(_on_game_state_changed)
	_create_placeholder_texture()
	print("[玩家] 你扮演的是：%s" % current_role)

func _create_placeholder_texture() -> void:
	var img := Image.create(24, 48, false, Image.FORMAT_RGBA8)
	img.fill(Color(0.2, 0.5, 1.0, 1.0))
	var tex := ImageTexture.create_from_image(img)
	if sprite:
		sprite.texture = tex

func _physics_process(delta: float) -> void:
	if current_state == State.PAUSED or current_state == State.TALKING:
		velocity.x = move_toward(velocity.x, 0, BASE_SPEED)
		move_and_slide()
		return

	if not is_on_floor():
		velocity.y += GRAVITY * delta

	var input_dir := Input.get_axis("move_left", "move_right")
	var current_speed := BASE_SPEED
	match current_state:
		State.ANALYZING: current_speed = ANALYZE_SPEED
		State.RACING: current_speed = RACING_SPEED

	if input_dir:
		velocity.x = input_dir * current_speed
		facing_right = (input_dir > 0)
		if current_state != State.RACING: current_state = State.WALKING
	else:
		velocity.x = move_toward(velocity.x, 0, current_speed)
		if current_state == State.WALKING: current_state = State.IDLE

	sprite.flip_h = not facing_right
	_update_animation()
	move_and_slide()
	_update_state_display()
	_check_interactables()

func _unhandled_input(event: InputEvent) -> void:
	if game_manager.current_state != GameManager.GameState.PLAYING and game_manager.current_state != GameManager.GameState.ANALYZING:
		return
	if event.is_action_pressed("analyze"):
		_toggle_analysis()
	if event.is_action_pressed("interact"):
		_attempt_interact()
	if event.is_action_pressed("ui_cancel"):
		_toggle_pause()

func _toggle_analysis() -> void:
	if current_state == State.ANALYZING:
		current_state = State.IDLE
		analyze_effect.visible = false
		_set_game_state(GameManager.GameState.PLAYING)
	else:
		current_state = State.ANALYZING
		analyze_effect.visible = true
		analyze_effect.modulate.a = 0.3
		_set_game_state(GameManager.GameState.ANALYZING)
		print("[分析] 你开始仔细观察周围的事物...")

func _attempt_interact() -> void:
	var interactables = get_tree().get_nodes_in_group("interactable")
	var nearest: Node = null
	var min_dist := INF
	for obj in interactables:
		if not obj.has_method("interact"): continue
		var dist = global_position.distance_to(obj.global_position)
		if dist < 80.0 and dist < min_dist:
			min_dist = dist
			nearest = obj
	if nearest:
		nearest.interact(self)

func _check_interactables() -> void:
	var interactables = get_tree().get_nodes_in_group("interactable")
	var nearest: Node = null
	var min_dist := INF
	for obj in interactables:
		if not obj.has_method("interact"): continue
		var dist = global_position.distance_to(obj.global_position)
		if dist < 80.0 and dist < min_dist:
			min_dist = dist
			nearest = obj
	interaction_prompt.visible = (nearest != null)
	if nearest and nearest.has_method("get_interaction_prompt"):
		interaction_prompt.text = "[E] " + nearest.get_interaction_prompt()

func _toggle_pause() -> void:
	if current_state == State.PAUSED:
		current_state = State.IDLE
		_set_game_state(GameManager.GameState.PLAYING)
	else:
		current_state = State.PAUSED
		_set_game_state(GameManager.GameState.PAUSED)

func _update_animation() -> void:
	if anim_player.is_playing(): return
	match current_state:
		State.IDLE: anim_player.play("idle")
		State.WALKING: anim_player.play("walk")
		State.ANALYZING: anim_player.play("analyze")
		State.RACING: anim_player.play("walk")
		State.PAUSED: anim_player.play("idle")

func _update_state_display() -> void:
	var status_text := ""
	match current_state:
		State.IDLE: status_text = "发呆中... | 背包: %d件 | %s" % [game_manager.player_items.size(), game_manager.get_formatted_time()]
		State.WALKING: status_text = "移动中 - %s" % current_role
		State.ANALYZING: status_text = "🔍 分析中... (速度-60%%)"
		State.TALKING: status_text = "💬 对话中..."
		State.RACING: status_text = "🏁 比赛中！冲鸭！"
		State.PAUSED: status_text = "⏸️ 已暂停 | ESC继续"
	state_label.text = status_text

func _set_state(new_state: State) -> void:
	current_state = new_state
	_update_animation()

func _on_game_state_changed(state: GameManager.GameState) -> void:
	match state:
		GameManager.GameState.MENU: current_state = State.IDLE
		GameManager.GameState.PLAYING: current_state = State.IDLE
		GameManager.GameState.DIALOGUE: current_state = State.TALKING
		GameManager.GameState.ANALYZING: current_state = State.ANALYZING
		GameManager.GameState.RACING: current_state = State.RACING
		GameManager.GameState.PAUSED: current_state = State.PAUSED

func _set_game_state(state: GameManager.GameState) -> void:
	game_manager.current_state = state
