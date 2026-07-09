## dialogue_box.gd - 对话框系统 | Godot 4.7
extends Control

signal dialogue_finished

@onready var panel: PanelContainer = $PanelContainer
@onready var name_label: Label = $PanelContainer/VBox/NameLabel
@onready var text_label: RichTextLabel = $PanelContainer/VBox/TextLabel
@onready var indicator: Label = $PanelContainer/VBox/HBox/Indicator

var dialogues: Array = []
var current_index := 0
var char_index := 0
var display_text := ""
var full_text := ""
var is_typing := false
var type_speed := 30.0  # characters per second
var skipRequested := false

func _ready() -> void:
	panel.visible = false
	indicator.text = "▼"
	indicator.visible = false

func start_dialogue(lines: Array) -> void:
	dialogues = lines
	current_index = 0
	panel.visible = true
	_show_line()

func _show_line() -> void:
	if current_index >= dialogues.size():
		_finish()
		return
	
	full_text = dialogues[current_index]
	display_text = ""
	char_index = 0
	is_typing = true
	skipRequested = false
	
	# Parse speaker name
	var line = full_text
	if line.begins_with("【") and line.find("】") > 0:
		var end = line.find("】")
		name_label.text = line.substr(1, end - 1)
		display_text = line.substr(end + 1).strip_edges()
	else:
		name_label.text = "系统"
		display_text = line
	
	text_label.text = ""
	indicator.visible = false

func _process(delta: float) -> void:
	if not is_typing:
		indicator.visible = true
		indicator.text = "▼" if current_index < dialogues.size() - 1 else "✓ 结束"
		return
	
	if skipRequested:
		text_label.text = display_text
		is_typing = false
		skipRequested = false
		return
	
	char_index += type_speed * delta
	var chars_to_show = int(char_index)
	if chars_to_show >= display_text.length():
		text_label.text = display_text
		is_typing = false
	else:
		text_label.text = display_text.substr(0, chars_to_show)

func _input(event: InputEvent) -> void:
	if not panel.visible: return
	
	if event.is_action_pressed("interact") or event.is_action_pressed("ui_accept"):
		if is_typing:
			skipRequested = true
		else:
			current_index += 1
			_show_line()

func _finish() -> void:
	panel.visible = false
	dialogue_finished.emit()
	queue_free()
