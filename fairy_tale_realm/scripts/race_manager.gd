## race_manager.gd - 比赛管理器 | Godot 4.7
extends Node2D

@export var turtle_path: NodePath
@export var rabbit_path: NodePath

@onready var turtle: CharacterBody2D = get_node_or_null(turtle_path)
@onready var rabbit: CharacterBody2D = get_node_or_null(rabbit_path)
@onready var turtle_progress: ProgressBar = $UI/TurtleProgress
@onready var rabbit_progress: ProgressBar = $UI/RabbitProgress
@onready var race_timer: Label = $UI/RaceTimer
@onready var start_button: Button = $UI/StartButton

var race_active := false
var race_time := 0.0
var turtle_distance := 0.0
var rabbit_distance := 0.0
const RACE_LENGTH := 1000.0

var game_manager: Node

func _ready() -> void:
	game_manager = get_node("/root/GameManager")
	if start_button:
		start_button.pressed.connect(_on_start_button_pressed)
	_update_progress_display()

func _process(delta: float) -> void:
	if not race_active:
		return
	
	race_time += delta
	
	# Update turtle
	if turtle and "is_racing" in turtle and turtle.is_racing:
		turtle_distance = turtle.global_position.x - 100.0
		turtle_progress.value = (turtle_distance / RACE_LENGTH) * 100.0
	
	# Update rabbit
	if rabbit and "is_racing" in rabbit and rabbit.is_racing:
		rabbit_distance = rabbit.global_position.x - 100.0
		rabbit_progress.value = (rabbit_distance / RACE_LENGTH) * 100.0
	
	# Update timer
	var minutes := int(race_time) / 60
	var seconds := int(race_time) % 60
	race_timer.text = "%02d:%02d" % [minutes, seconds]
	
	# Check win condition
	_check_race_end()

func _on_start_button_pressed() -> void:
	start_race()

func start_race() -> void:
	if race_active:
		return
	
	race_active = true
	race_time = 0.0
	turtle_distance = 0.0
	rabbit_distance = 0.0
	
	if turtle and turtle.has_method("start_race"):
		turtle.start_race()
	if rabbit and rabbit.has_method("start_race"):
		rabbit.start_race()
	
	game_manager.start_race()
	
	if start_button:
		start_button.visible = false
	
	print("[RaceManager] 比赛开始！")

func _check_race_end() -> void:
	if turtle_distance >= RACE_LENGTH:
		_end_race("turtle")
	elif rabbit_distance >= RACE_LENGTH:
		_end_race("rabbit")

func _end_race(winner: String) -> void:
	race_active = false
	
	if turtle and turtle.has_method("stop_race"):
		turtle.stop_race()
	if rabbit and rabbit.has_method("stop_race"):
		rabbit.stop_race()
	
	game_manager.finish_race()
	
	print("[RaceManager] 比赛结束！获胜者: %s" % winner)

func _update_progress_display() -> void:
	if turtle_progress:
		turtle_progress.value = 0.0
	if rabbit_progress:
		rabbit_progress.value = 0.0
	if race_timer:
		race_timer.text = "00:00"
