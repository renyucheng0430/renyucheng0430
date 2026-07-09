## rabbit.gd - 兔子NPC | Godot 4.7
extends CharacterBody2D

const RABBIT_SPEED := 200.0
const GRAVITY := 800.0
var is_asleep := false
var is_racing := false

enum RabbitState { IDLE, CONFIDENT, SLEEPY, ASLEEP, RACING, DEFEATED }
var current_state: RabbitState = RabbitState.IDLE

@onready var sprite: Sprite2D = $Sprite2D
@onready var anim_player: AnimationPlayer = $AnimationPlayer
@onready var thought_bubble: Control = $ThoughtBubble
@onready var thought_label: Label = $ThoughtBubble/ThoughtLabel
@onready var interact_label: Label = $InteractLabel
@onready var sleep_indicator: Control = $SleepIndicator

var game_manager: Node

func _ready() -> void:
	game_manager = get_node("/root/GameManager")
	add_to_group("interactable")
	thought_bubble.visible = false
	sleep_indicator.visible = false
	interact_label.text = "[E] 交互"
	_load_character_texture()
	print("[兔子] 我是森林里跑得最快的兔子！")

func _load_character_texture() -> void:
	if sprite:
		sprite.texture = load("res://assets/rabbit.png")

func _physics_process(delta: float) -> void:
	# 重力
	if not is_on_floor():
		velocity.y += GRAVITY * delta
	
	if is_racing:
		var speed = 0.0 if is_asleep else RABBIT_SPEED
		velocity.x = speed
		if randf() < 0.001 * delta * 60 and not is_asleep:
			_start_sleep()
		if global_position.x > 1200:
			global_position.x = 1200
	
	move_and_slide()
	_update_interaction_prompt()

func get_interaction_prompt() -> String:
	match current_state:
		RabbitState.ASLEEP: return "叫醒兔子？"
		RabbitState.RACING: return "给兔子加油"
		RabbitState.DEFEATED: return "安慰兔子"
	return "和兔子聊天"

func interact(caller: Node) -> void:
	game_manager._set_game_state(GameManager.GameState.DIALOGUE)
	match current_state:
		RabbitState.IDLE, RabbitState.CONFIDENT: _show_confident_dialogue()
		RabbitState.SLEEPY: _show_sleepy_dialogue()
		RabbitState.ASLEEP: _show_asleep_dialogue()
		RabbitState.RACING: _show_racing_dialogue()
		RabbitState.DEFEATED: _show_defeat_dialogue()
		_: _show_confident_dialogue()

func _show_dialogue(dialogues: Array) -> void:
	if dialogues.is_empty(): return
	var scene = preload("res://scenes/dialogue_box.tscn")
	var dialog = scene.instantiate()
	get_tree().current_scene.add_child(dialog)
	dialog.dialogue_finished.connect(_on_dialogue_finished)
	dialog.start_dialogue(dialogues)

func _show_confident_dialogue() -> void:
	_show_dialogue(game_manager.npc_dialogues.get("rabbit_confident", []))

func _show_sleepy_dialogue() -> void:
	_show_dialogue(game_manager.npc_dialogues.get("rabbit_sleepy", []))

func _show_asleep_dialogue() -> void:
	_show_dialogue(["【兔子】: (睡得正香) ...zzZ...", "【系统】: 🐰 兔子睡得很沉..."])

func _show_racing_dialogue() -> void:
	_show_dialogue(["【兔子】: 等着瞧吧！我会轻松获胜的！", "【兔子】: 哈，乌龟想赢我？做梦！"])

func _show_defeat_dialogue() -> void:
	_show_dialogue(game_manager.npc_dialogues.get("rabbit_defeat", []))

var _turtle_node: Node = null

func _update_interaction_prompt() -> void:
	if not is_instance_valid(interact_label):
		return
	if _turtle_node == null:
		_turtle_node = get_tree().get_first_node_in_group("player_controlled")
	if not is_instance_valid(_turtle_node):
		interact_label.visible = false
		return
	var dist = global_position.distance_to(_turtle_node.global_position)
	interact_label.visible = dist < 100.0

func _on_dialogue_finished() -> void:
	game_manager._set_game_state(GameManager.GameState.PLAYING)

func _start_sleep() -> void:
	is_asleep = true
	current_state = RabbitState.ASLEEP
	sleep_indicator.visible = true
	thought_bubble.visible = true
	thought_label.text = "💤"
	anim_player.play("sleep")
	print("[兔子] 😴 兔子睡着了！")

func start_race() -> void:
	is_racing = true
	current_state = RabbitState.RACING
	global_position.x = 100

func stop_race() -> void:
	is_racing = false
	if current_state == RabbitState.ASLEEP:
		current_state = RabbitState.DEFEATED
	anim_player.play("idle")
