## game_manager.gd - Game Global Manager (AutoLoad)
extends Node

# Signals (Godot 4 style)
signal quest_completed(rating: QuestRating)
signal hidden_quest_triggered
signal item_obtained(item_id: String)
signal time_changed(hour: int)
signal game_state_changed(state: GameState)
signal race_started
signal race_finished(winner: String)

enum ItemQuality { RUBBISH = 0, NORMAL = 1, FINE = 2, EPIC = 3, LEGENDARY = 4 }
enum QuestRating { UNINTERESTING = 0, CRAZY_DIARY = 1, FOAM_ROAM = 2, STAR_TRAVEL = 3, DREAM_JOURNEY = 4 }
enum GameState { MENU, PLAYING, DIALOGUE, ANALYZING, RACING, PAUSED, GAME_OVER }

var current_state: GameState = GameState.MENU:
	set = _set_game_state

var player_name := "Player"
var player_age := 12
var player_items: Array[Dictionary] = []
var gold := 0
var current_quest_completed := false
var is_hidden_quest_triggered := false
var turtle_analyzed := false
var hidden_path_found := false

# Time: game 1 day = 1 real hour
var game_time := 8  # 0-23 hours
var day_count := 1

# Race state
var race_active := false
var race_progress := {"turtle": 0.0, "rabbit": 0.0}
const RACE_DISTANCE := 1000.0

# Item database
var item_database := {}

# Dialogue database
var npc_dialogues := {}

func _ready() -> void:
	_init_item_database()
	_init_dialogue_database()
	print("[GameManager] Fairy Tale Realm v4.7 initialized!")

func _init_item_database() -> void:
	item_database = {
		"turtle_shell": {"name": "Turtle Shell", "quality": ItemQuality.NORMAL, "description": "A 100-pound turtle shell. Very heavy but safe.", "icon": "TS", "stackable": false},
		"rabbit_food":  {"name": "Rabbit Food", "quality": ItemQuality.RUBBISH, "description": "Some wilted grass. The rabbit says: 'Really?'", "icon": "RF", "stackable": true, "count": 1},
		"golden_carrot":{"name": "Golden Carrot", "quality": ItemQuality.LEGENDARY, "description": "A legendary carrot that grants super speed!", "icon": "GC", "stackable": false},
		"muscle_report":{"name": "Turtle Muscle Analysis", "quality": ItemQuality.EPIC, "description": "Detailed analysis shows turtle has incredibly developed muscles!", "icon": "MA", "stackable": false},
		"hidden_path_map":{"name": "Hidden Path Map", "quality": ItemQuality.LEGENDARY, "description": "Secret path map revealed by the turtle!", "icon": "HM", "stackable": false},
		"trophy":       {"name": "Race Champion Trophy", "quality": ItemQuality.LEGENDARY, "description": "You won the race!", "icon": "TR", "stackable": false}
	}

func _init_dialogue_database() -> void:
	npc_dialogues = {
		"turtle_idle": [
			"[Turtle]: Ah... such nice weather, perfect for sunbathing.",
			"[Turtle]: I heard the rabbit and I are racing? Let me rest first...",
			"[Turtle]: (slowly extends limbs)... Hmm? Why are you looking at me?",
			"[Hint]: Observe the turtle carefully, you might discover a secret..."
		],
		"turtle_racing": ["[Turtle]: Go! I'm crawling as fast as I can!", "[Turtle]: I'm slow but I never stop!"],
		"turtle_victory": ["[Turtle]: I... I won?! Impossible!", "[Turtle]: Did the rabbit fall asleep again?"],
		"turtle_secret": ["[Turtle]: You discovered my secret!", "[Turtle]: I secretly train every day, my muscles are incredibly developed!", "[Turtle]: Those hidden paths only muscular turtles can use!", "[System]: Hidden story triggered! Dream Journey rating!"],
		"rabbit_idle": ["[Rabbit]: Hi! I'm the fastest rabbit in the forest!", "[Rabbit]: Race the turtle? I could win with my eyes closed!"],
		"rabbit_confident": ["[Rabbit]: Just wait, I'll win easily!", "[Rabbit]: Hmph, the turtle wants to beat me? Dream on!"],
		"rabbit_sleepy": ["[Rabbit]: So sleepy... sunbathing is so comfortable...", "[Rabbit]: I'll just nap a bit... won't oversleep...zzZ"],
		"rabbit_defeat": ["[Rabbit]: W-what?! I lost?!", "[Rabbit]: No way! I'm so fast!"]
	}

func _set_game_state(new_state: GameState) -> void:
	current_state = new_state
	game_state_changed.emit(new_state)

func add_item(item_id: String) -> bool:
	if not item_database.has(item_id):
		push_warning("[GameManager] Unknown item ID: " + item_id)
		return false
	var item = item_database[item_id].duplicate(true)
	item["id"] = item_id
	for existing in player_items:
		if existing.get("id") == item_id and existing.get("stackable", false):
			existing["count"] += 1
			item_obtained.emit(item_id)
			return true
	player_items.append(item)
	item_obtained.emit(item_id)
	return true

func remove_item(item_id: String) -> bool:
	for i in range(player_items.size()):
		if player_items[i].get("id") == item_id:
			player_items.remove_at(i)
			return true
	return false

func has_item(item_id: String) -> bool:
	for item in player_items:
		if item.get("id") == item_id:
			return true
	return false

func get_quality_name(quality: ItemQuality) -> String:
	match quality:
		ItemQuality.RUBBISH: return "Rubbish"
		ItemQuality.NORMAL: return "Normal"
		ItemQuality.FINE: return "Fine"
		ItemQuality.EPIC: return "Epic"
		ItemQuality.LEGENDARY: return "Legendary"
	return "Unknown"

func get_quality_color(quality: ItemQuality) -> Color:
	match quality:
		ItemQuality.RUBBISH: return Color("#9E9E9E")
		ItemQuality.NORMAL: return Color("#4CAF50")
		ItemQuality.FINE: return Color("#2196F3")
		ItemQuality.EPIC: return Color("#9C27B0")
		ItemQuality.LEGENDARY: return Color("#FF9800")
	return Color.WHITE

func get_formatted_time() -> String:
	var hour = game_time
	var period = "AM" if hour < 12 else "PM"
	var display_hour = hour if hour <= 12 else hour - 12
	if display_hour == 0:
		display_hour = 12
	return "%s %d:00" % [period, display_hour]

func advance_time(hours: int = 1) -> void:
	game_time += hours
	if game_time >= 24:
		game_time -= 24
		day_count += 1
	time_changed.emit(game_time)

func trigger_turtle_analysis() -> void:
	if not is_hidden_quest_triggered:
		is_hidden_quest_triggered = true
		turtle_analyzed = true
		add_item("muscle_report")
		add_item("hidden_path_map")
		hidden_quest_triggered.emit()

func start_race() -> void:
	if race_active: return
	race_active = true
	race_progress = {"turtle": 0.0, "rabbit": 0.0}
	_set_game_state(GameState.RACING)
	race_started.emit()

func update_race(delta: float) -> void:
	if not race_active: return
	var turtle_speed = 20.0
	var rabbit_speed = 200.0
	if randf() < 0.002: rabbit_speed = 0.0
	race_progress["turtle"] += turtle_speed * delta
	race_progress["rabbit"] += rabbit_speed * delta
	if race_progress["turtle"] >= RACE_DISTANCE or race_progress["rabbit"] >= RACE_DISTANCE:
		finish_race()

func finish_race() -> void:
	race_active = false
	_set_game_state(GameState.PLAYING)
	var winner = "turtle" if race_progress["turtle"] >= race_progress["rabbit"] else "rabbit"
	if winner == "turtle":
		print("[Race] Turtle wins!")
		complete_quest(is_hidden_quest_triggered)
	else:
		print("[Race] Rabbit wins...")
	race_finished.emit(winner)

func complete_quest(is_hidden: bool = false) -> void:
	var rating: QuestRating
	if is_hidden:
		rating = QuestRating.DREAM_JOURNEY
		add_item("golden_carrot")
		add_item("trophy")
		print("[Quest Complete] Dream Journey!")
	else:
		rating = QuestRating.FOAM_ROAM
		add_item("rabbit_food")
		print("[Quest Complete] Foam Roam!")
	current_quest_completed = true
	quest_completed.emit(rating)

func get_quest_rating_name(rating: QuestRating) -> String:
	match rating:
		QuestRating.UNINTERESTING: return "Boring"
		QuestRating.CRAZY_DIARY: return "Crazy Diary"
		QuestRating.FOAM_ROAM: return "Foam Roam"
		QuestRating.STAR_TRAVEL: return "Star Travel"
		QuestRating.DREAM_JOURNEY: return "Dream Journey"
	return "Unknown"
