## main.gd - Main Scene Controller | Godot 4.7
## Fairy Tale Realm - Turtle vs Rabbit Race
## Responsibilities: Scene initialization, HUD management, analysis interaction, race progress UI

extends Node2D

# ============================================================
# Node References
# ============================================================
@onready var turtle: CharacterBody2D = $Turtle
@onready var rabbit: CharacterBody2D = $Rabbit
@onready var race_manager: Node2D = $RaceManager
@onready var camera: Camera2D = $Camera2D
@onready var time_label: Label = $HUD/TopBar/TimeLabel
@onready var item_count_label: Label = $HUD/TopBar/ItemCount
@onready var inventory_btn: Button = $HUD/InventoryBtn
@onready var inventory_panel: PanelContainer = $HUD/InventoryPanel
@onready var inventory_list: VBoxContainer = $HUD/InventoryPanel/InventoryScroll/InventoryList
@onready var close_btn: Button = $HUD/CloseInventory
@onready var turtle_progress: ProgressBar = $RaceManager/UI/TurtleProgress
@onready var rabbit_progress: ProgressBar = $RaceManager/UI/RabbitProgress
@onready var analysis_tip: Label = $HUD/AnalysisTip
@onready var hidden_path: Line2D = $World/HiddenPath

# ============================================================
# Global Reference
# ============================================================
var game_manager: Node

# ============================================================
# Lifecycle
# ============================================================
func _ready() -> void:
	game_manager = get_node("/root/GameManager")
	game_manager._set_game_state(GameManager.GameState.PLAYING)
	
	# Set camera follow
	camera.position = turtle.global_position
	
	# Connect signals
	game_manager.time_changed.connect(_on_time_changed)
	game_manager.item_obtained.connect(_on_item_obtained)
	game_manager.hidden_quest_triggered.connect(_on_hidden_quest_triggered)
	game_manager.race_started.connect(_on_race_started)
	game_manager.race_finished.connect(_on_race_finished)
	game_manager.game_state_changed.connect(_on_game_state_changed)
	
	# Connect buttons
	inventory_btn.pressed.connect(_on_inventory_btn_pressed)
	close_btn.pressed.connect(_on_close_inventory_pressed)
	
	# Set initial UI
	_update_time_display()
	_update_item_count()
	
	print("[Main] Fairy Tale Realm - Turtle vs Rabbit Race loaded!")
	print("[Hint] Controls:")
	print("  WASD / Arrow Keys - Move")
	print("  E - Interact with rabbit")
	print("  S - Focus mode (reveals hidden shortcuts)")
	print("  Up/W during race - Sprint")
	print("  ESC - Pause")

func _physics_process(delta: float) -> void:
	# Camera follows turtle
	camera.position.x = lerp(camera.position.x, turtle.global_position.x, 0.08)
	camera.position.y = lerp(camera.position.y, turtle.global_position.y, 0.08)
	
	# Update race progress display
	if game_manager.race_active:
		var total = GameManager.RACE_DISTANCE
		turtle_progress.value = clamp(game_manager.race_progress["turtle"] / total * 100, 0, 100)
		rabbit_progress.value = clamp(game_manager.race_progress["rabbit"] / total * 100, 0, 100)

# ============================================================
# Signal Callbacks
# ============================================================
func _on_time_changed(_hour: int) -> void:
	_update_time_display()

func _on_item_obtained(_item_id: String) -> void:
	_update_item_count()
	_update_inventory_display()

func _on_hidden_quest_triggered() -> void:
	# Show hidden path
	hidden_path.visible = true
	_update_inventory_display()
	print("[Main] Hidden path revealed on map!")

func _on_race_started() -> void:
	analysis_tip.visible = false
	print("[Main] Race started!")

func _on_race_finished(winner: String) -> void:
	turtle_progress.value = 100.0 if winner == "turtle" else turtle_progress.value
	rabbit_progress.value = 100.0 if winner == "rabbit" else rabbit_progress.value
	
	var msg = "Race Over! %s wins!" % ("Turtle" if winner == "turtle" else "Rabbit")
	analysis_tip.text = msg
	analysis_tip.visible = true

func _on_game_state_changed(state: GameManager.GameState) -> void:
	# Update UI based on game state
	match state:
		GameManager.GameState.PLAYING:
			analysis_tip.visible = true
		GameManager.GameState.DIALOGUE:
			analysis_tip.visible = false
		GameManager.GameState.ANALYZING:
			analysis_tip.visible = true
			analysis_tip.text = "Focus mode on — sneak near the shortcut marker and press E to discover!"
			analysis_tip.add_theme_color_override("font_color", Color(1, 0.9, 0.3, 1))
		GameManager.GameState.PAUSED:
			analysis_tip.text = "Paused - Press ESC to continue"
			analysis_tip.visible = true

# ============================================================
# UI Updates
# ============================================================
func _update_time_display() -> void:
	time_label.text = game_manager.get_formatted_time()

func _update_item_count() -> void:
	item_count_label.text = "Items: %d" % game_manager.player_items.size()

func _update_inventory_display() -> void:
	# Clear old items
	for child in inventory_list.get_children():
		child.queue_free()
	
	if game_manager.player_items.is_empty():
		var empty_label = Label.new()
		empty_label.text = "   (Inventory is empty)"
		empty_label.add_theme_color_override("font_color", Color(0.5, 0.5, 0.5, 1))
		empty_label.add_theme_font_size_override("font_size", 16)
		inventory_list.add_child(empty_label)
		return
	
	for item in game_manager.player_items:
		var item_label = Label.new()
		var quality_name = game_manager.get_quality_name(item["quality"])
		var icon = item.get("icon", "*")
		var item_name = item["name"]
		var count = item.get("count", 1)
		var count_str = " x%d" % count if count > 1 else ""
		item_label.text = "  %s %s %s%s" % [icon, item_name, quality_name, count_str]
		
		var color = game_manager.get_quality_color(item["quality"])
		item_label.add_theme_color_override("font_color", color)
		item_label.add_theme_font_size_override("font_size", 18)
		
		var panel = PanelContainer.new()
		var panel_style = StyleBoxFlat.new()
		panel_style.bg_color = Color(0.1, 0.08, 0.05, 0.6)
		panel_style.corner_radius_top_left = 4
		panel_style.corner_radius_top_right = 4
		panel_style.corner_radius_bottom_right = 4
		panel_style.corner_radius_bottom_left = 4
		panel.add_theme_stylebox_override("panel", panel_style)
		panel.add_theme_constant_override("margin_left", 8)
		panel.add_theme_constant_override("margin_top", 4)
		panel.add_theme_constant_override("margin_right", 8)
		panel.add_theme_constant_override("margin_bottom", 4)
		panel.add_child(item_label)
		inventory_list.add_child(panel)

# ============================================================
# Button Callbacks
# ============================================================
func _on_inventory_btn_pressed() -> void:
	_update_inventory_display()
	inventory_panel.visible = true
	inventory_btn.disabled = true

func _on_close_inventory_pressed() -> void:
	inventory_panel.visible = false
	inventory_btn.disabled = false
