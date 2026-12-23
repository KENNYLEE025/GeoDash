# Kenny Lee - GeoDash 3D

## Overview

GeoDash is a C++ game programming project built using a custom game engine, with 2D side-scrolling cube gameplay, XML-driven level data, textured objects, UI navigation, audio management, and Dear ImGui debugging tools.

The project demonstrates:

- Automatic horizontal movement and a manually controlled test level.
- Fixed-timestep player physics (240 Hz, with a maximum of 16 physics steps per rendered frame), gravity, jumping, rotation, platform collision, and hazard detection.
- Input buffering for jump rings, automatic jump pads, gravity reversal, and five horizontal speed settings.
- Orthographic camera tracking, level progress, attempt counts, jump counts, and elapsed gameplay time.
- Data-driven level, sprite, menu texture, and audio definitions.
- Game state management for the main menu, settings, level selection, tutorial screen, gameplay, pause, crash, and completion.
- In-engine diagnostics for player coordinates, hitboxes, textures, invincibility, and level grids.
- A separate browser-based GD Object Visualizer for inspecting level placements and exporting XML.

### Running the Project

1. Extract the project archive.
2. Open the `Run` folder.
3. Launch `GeoDash_Release_x64.exe`. Keep the executable, FMOD DLLs, and `Data` directory together.

For source development, open `GeoDash.sln` in Visual Studio with the project's custom engine dependencies available.

### Project Structure

| Path | Purpose |
| --- | --- |
| `Code/Game/` | Game-specific C++ source and headers |
| `Run/Data/Definitions/LevelProperties.xml` | Level metadata and placed objects |
| `Run/Data/Definitions/SpriteProperties.xml` | Object textures, local bounds, and debug colors |
| `Run/Data/Definitions/MenuTextures.xml` | Named UI textures |
| `Run/Data/Definitions/AudioProperties.xml` | Music and sound effect definitions |
| `Run/Data/Textures/` | Game and UI textures |
| `Run/Data/Audio/` | Music and sound effects |
| `Run/Data/Fonts/` | Bitmap fonts |
| `Run/Data/Converter/index.html` | Bundled browser-based GD Object Visualizer |

## Controls

### Gameplay - Keyboard and Mouse

| Input | Action |
| --- | --- |
| `Space`, `Up Arrow`, or `Left Mouse Button` | Jump while grounded; hold to jump again upon landing. A fresh held input can activate a supported jump ring when overlapping it. |
| `A` | Move left when automatic scrolling is disabled (Test Level). |
| `D` | Move right when automatic scrolling is disabled (Test Level). |
| `Esc` | Pause gameplay. |

The available level selections are Tutorial, Fire Aura, Base After Base, Cant Let Go, and Test Level. Normal levels automatically move the player forward. Jump pads activate on contact; rings require jump input.

### Menus and Navigation

| Screen | Input | Action |
| --- | --- | --- |
| Main Menu | `Space` | Open level selection. |
| Main Menu | `Esc` | Quit the application. |
| Settings / How to Play | `Esc` | Return to the main menu. |
| Level Selection | `Left Arrow` / `Right Arrow` | Cycle between levels; wraps at either end. |
| Level Selection | `Space` | Start the selected level. |
| Level Selection | `Esc` | Return to the main menu. |
| Paused Menu | `Space` | Resume gameplay. |
| Paused Menu | `Esc` | Return to level selection. |
| Crash Screen | `Space` | Retry the level. |
| Crash Screen | `Esc` | Return to level selection. |
| Completion Screen | `Space` / `Esc` | Return to level selection. |
| UI screens | `Left Mouse Button` | Activate buttons; drag the music or SFX slider in settings. |

### Developer and Debug Controls

| Input | Action |
| --- | --- |
| `Tab` | Toggle Dear ImGui debug windows. |
| `G` | Toggle the level grid during gameplay. |
| `H` | Toggle player and object hitbox visualization. |
| `T` | Toggle the player texture on press. Also sets the application's slow-motion flag while held. |
| `I` | Toggle player invincibility (labeled No Clip in the debug UI). |
| `F1` | Force the crash screen during gameplay. |
| `F2` | Force the level-complete screen during gameplay. |
| `F8` | Delete and recreate the Game instance. |
| `P` | Toggle the application-level pause flag. |
| `O` | Clear the pause flag and request a pause after the next update. |

**Implementation notes:** F1/F2 are reversed in the current ImGui text; the mappings above reflect the actual handlers. The application computes a modified delta for T/P/O, but does not pass that delta into Game::Update(), which reads its own clock. Consequently, slow motion, debug pause, and frame stepping are not guaranteed to affect gameplay. Use Esc for the regular pause menu. No gamepad bindings are implemented in the supplied game-specific source.

The ImGui Level Information window displays the level name, ID, object count, finish position, and grid toggle. Player Information provides texture, hitbox, and invincibility toggles, plus position, grounded state, and gravity direction. Invincibility suppresses supported lethal collisions; it is not unrestricted free movement.

## GD Object Visualizer

The Geometry Dash Object Placement Map is a local HTML/CSS/JavaScript utility for analyzing imported level data and preparing object definitions for GeoDash. It is separate from the native executable.

### Opening the Visualizer

Open `Run/Data/Converter/index.html` in a modern web browser. The updated visualizer source supplied separately adds `.gdlvl` support and improved decoding. Use that updated HTML in place of the older bundled file to access the features documented below. Compressed imports require browser support for the DecompressionStream gzip API.

### Supported Level Inputs (Updated Visualizer)

| Format | Handling |
| --- | --- |
| `.gdlvl` | Decodes the official export format (Base64-encoded gzip XML/plist). |
| `.gmd` | Reads compatible GDShare-style level data. |
| `.xml`, `.plist` | Extracts a single level dictionary's k4 data using abbreviated or standard plist tags. |
| `.txt` | Reads raw comma/semicolon-delimited level strings or compressed Base64 data. |
| `.json` | Supports JSON-like exports containing a k4 string, not arbitrary object arrays. |
| `.gz` | Decompresses raw gzip file bytes before parsing. |
| `.html` | Accepted by the file picker, but contents must match a supported level encoding; arbitrary HTML is not a supported level format. |
| `CCLocalLevels.dat` | Uses the separate Created Levels importer; supports readable XML/plist, gzip, and the implemented XOR/Base64 decoding paths. |

### Importing and Inspecting a Level

1. Select a file under **Import custom level**.
2. Click **Load Level**.
3. Use the object-ID summary and coordinate grid to inspect the layout.
4. Enter comma-separated object IDs under **Show only object ID**, then click **Apply**.
5. Click **Show all** to remove filtering.

| Visualizer Control | Purpose |
| --- | --- |
| Load Level | Decode the chosen file and display its objects. |
| Reload Current | Reload the embedded sample level, if available. |
| Zoom + / Zoom - | Increase or decrease the map zoom. |
| Mouse wheel | Zoom around the cursor position. |
| Click and drag | Pan across the map. |
| Reset View | Restore the initial viewport. |
| Cursor readout | Display coordinates in GD units and tiles. |
| Top object IDs | Summarize object counts by ID. |
| Export XML | Download the complete parsed level as XML, regardless of the current filter. |

One tile is 30 GD units. Objects are represented by colored boxes based on their IDs, positions, and scale. The boxes are placement approximations rather than the game's actual texture and collision geometry.

### Created Levels

1. Select a compatible local save file under **Import saved levels**.
2. Click **Load Saved Levels**.
3. Search by level name, creator, ID, or save key.
4. Sort by position, name, object count, editor time, size, level ID, attempts, or folder, with optional descending order.
5. Click **View Level** on a row with available level data to inspect it in the map.

### XML Export and Game Integration

- The exporter writes a single `Level` element with source name, object count, GD units per tile, music ID, default start speed, and finish X position (rightmost object X plus 30 units).
- Each `Object` records ID, X/Y position, tile coordinates, rotation, flips, color references, groups, editor and Z layers, ordering, and scale values.
- For game integration, place the exported Level element under the existing GeometryDashLevel root in `Run/Data/Definitions/LevelProperties.xml`, preserving the other levels and using a unique source name.
- The game currently selects levels by hard-coded source names in `Game::CreateLevelsAndObjects()`; new selectable levels require corresponding game-side registration and UI changes.
- Ensure imported object IDs have corresponding sprite definitions and supported collision metadata.

**Runtime limitations:** The native level parser currently consumes object ID, position, rotation, and X/Y flips. It does not apply exported colors, groups, layers, or scale. It loads default start speed into metadata, but the Player currently initializes at 1x speed. Runtime object transforms use 90-degree rotation categories. Unrecognized sprite IDs are skipped. The visualizer is not a full level editor or trigger simulator.

### Visualizer Processing Functions

| Function | Purpose |
| --- | --- |
| `loadSelectedFile()` | Read selected file bytes, decompress gzip if needed, and import text. |
| `getLevelDataFromImportedText()` | Detect and decode supported text, Base64, XML/plist, and k4 JSON-like formats. |
| `extractLevelDataFromXml()` | Find the single level dictionary and its k4 data and song fallback. |
| `decodeLevelDataString()` | Decode raw or compressed inner level data. |
| `parseObjectsFromLevelString()` | Convert object key/value segments into placement records. |
| `parseLevelMetadataFromLevelString()` | Extract starting speed and music metadata. |
| `renderLevel()` | Store the loaded level and refresh the map and summary. |
| `computeMapTransform()` | Calculate the coordinate mapping from GD units to SVG space. |
| `renderGrid()`, `renderGridLabels()`, `renderObjects()` | Draw grid lines, labels, and object placements. |
| `applyFilter()`, `clearFilter()` | Change visible object IDs. |
| `zoomAt()`, `resetView()` | Manage the SVG viewport. |
| `decodeSavedLevelsDat()`, `parseSavedLevelsFromXml()` | Decode local save data and extract the level list. |
| `loadSavedLevelsFile()`, `renderSavedLevelsList()`, `loadSavedLevelByIndex()` | Import, list, and open saved levels. |
| `exportObjectsXml()` | Serialize the full object set and download XML. |

## Functions for All Classes

The following reference covers every explicitly declared member function of all 12 game-defined classes in Code/Game, including default constructors, destructors, and overloads. Declarations without implementations and placeholder methods are identified. Engine-library classes referenced by the project are external to this archive.

### App

**Files:** [`App.hpp`](Code/Game/App.hpp), [`App.cpp`](Code/Game/App.cpp)

Application lifecycle and engine frame loop.

| Function | Description |
| --- | --- |
| `App()` | Create the engine and game, register quit callback, and populate the console. |
| `~App()` | Delete the Game and engine instances. |
| `void RunFrame()` | Compute frame timing and debug flags, then run engine BeginFrame, Update, Render, and EndFrame. |
| `void Update()` | Handle console mode and dispatch keyboard input and game updates. |
| `void Render() const` | Clear the screen, render the game, and draw the developer console. |
| `void SetIsQuitting()` | Set the application termination flag. |
| `bool IsQuitting() const` | Return the application termination flag. |
| `void TestNewFunction()` | Declared test hook; no implementation found in the supplied source. |
| `void UpdateInputFromKeyboard()` | Read application debug keys, update flags, and recreate Game on F8. |
| `void AddTextToDevConsole()` | Print help and whitebox controls and fire the help event. |
| `static bool OnEventQuit(EventArgs& args)` | Static quit-event callback that requests application termination. |

### Game

**Files:** [`Game.hpp`](Code/Game/Game.hpp), [`Game.cpp`](Code/Game/Game.cpp)

Central game state, resource initialization, gameplay coordination, and rendering.

| Function | Description |
| --- | --- |
| `Game()` | Initialize the game clock and call Startup. |
| `~Game()` | Shut down audio and cameras. |
| `void Startup()` | Load definitions, initialize fonts, cameras, audio, UI, grid, and initial level selection. |
| `void StartMusicLoop()` | Start the legacy menu music playback channel. |
| `void CreatePlayer()` | Create the player if absent and reset one-time audio event flags. |
| `void CreateLevelsAndObjects()` | Recreate level handlers using registered level source names. |
| `void DeletePlayer()` | Delete the active player and clear its pointer. |
| `void DeleteLevelsAndObjects()` | Delete level handlers and clear the handler vector. |
| `void InitializeAudio()` | Create AudioHandler and start default music. |
| `void InitializeCameras()` | Allocate and configure the orthographic screen camera. |
| `void InitializeUIHandler()` | Create UIHandler and switch to the main menu. |
| `void InitializeLevelGrid()` | Build reusable debug grid geometry at 30-unit intervals. |
| `void InitializeFonts()` | Load the bitmap font. |
| `void Shutdown()` | Delete the player, level handlers, and UI handler. |
| `void ShutdownAudio()` | Delete AudioHandler and release audio definition records. |
| `void ShutdownCameras()` | Delete the screen camera. |
| `void Update()` | Update UI actions, dispatch state-specific behavior, update the active player and level, and toggle ImGui. |
| `void Update_MenuStateInput()` | Handle Space for level selection and Esc to quit. |
| `void Update_MainMenuSettingsInput()` | Handle Esc to return from main settings. |
| `void Update_LevelSelectStateInput()` | Handle level browsing, selection confirmation, and returning to the main menu. |
| `void Update_HowToPlayInput()` | Handle Esc to leave the tutorial screen. |
| `void Update_InGameStateInput(float deltaSeconds)` | Handle grid toggle, audio state, completion, pause, and force crash/complete keys. |
| `void Update_PausedGameStateInput()` | Handle resume and return-to-level-selection inputs. |
| `void Update_LevelCompleteStateInput()` | Handle leaving the completion screen. |
| `void Update_LevelCrashStateInput()` | Handle retrying or leaving the crash screen. |
| `void Update_OnEventGoToUIAction(UIAction action)` | Dispatch UIAction values and create, recreate, or delete gameplay objects as needed. |
| `void ChangeGameState(UIGameHandlerID gameStateID)` | Change game state and synchronize UI and audio. |
| `void HandlePlayerCrashAudio()` | Trigger player crash audio once per player instance. |
| `void HandleLevelCompleteAudio()` | Trigger level completion audio once per player instance. |
| `void Update_OnConsoleOpenFull()` | Handle music pause/resume conditions when the developer console is open or hidden. |
| `void Update_ImGUI(float deltaSeconds)` | Render ImGui test, level, and player information windows. |
| `void Update_ImGUI_LevelDebugInfo()` | Display level metadata and grid toggle. |
| `void Update_ImGUI_PlayerInfo()` | Display player diagnostics and visual/invincibility toggles. |
| `void Render() const` | Select the render path for the current game state and render UI. |
| `void RenderUI() const` | Delegate screen rendering to UIHandler. |
| `void Render_AttractMode() const` | Placeholder for attract-mode world rendering; currently empty. |
| `void Render_WhiteboxLevel() const` | Render the ground, optional grid, level objects, and player through the player camera. |
| `void RenderGrid() const` | Draw the cached debug grid vertices. |
| `void RenderGround() const` | Draw the horizontal ground line. |
| `void ResetGameplayStatsOnLevel()` | Reset attempts, jumps, and elapsed level time. |

### Player

**Files:** [`Player.hpp`](Code/Game/Player.hpp), [`Player.cpp`](Code/Game/Player.cpp)

Cube gameplay, input, collision response, camera, progression, and debug rendering.

| Function | Description |
| --- | --- |
| `Player() = default` | Default constructor using member defaults. |
| `Player(Game* owner)` | Initialize the camera, spawn position and texture; increment the attempt count. |
| `~Player()` | Release the player camera. |
| `void InitializePlayerTexture()` | Load the player texture through the renderer. |
| `void InitializePlayerCamera()` | Create and configure an orthographic camera. |
| `void ShutdownPlayerCamera()` | Delete the player camera and clear its pointer. |
| `void ResetPlayerPosition()` | Reset spawn position, previous position, and hitbox geometry. |
| `void Update(float deltaSeconds)` | Update input, completion, movement, camera, timer, crash state, visuals, and progress. |
| `void UpdateMovement_HorizontalInput(float deltaSeconds)` | Set horizontal speed for auto-scroll or A/D movement. |
| `void Update_PlayerVisuals()` | Toggle cube texture and hitbox rendering using T and H. |
| `void UpdateMovement_Camera()` | Adjust camera vertical position with a dead zone and update its orthographic bounds. |
| `void UpdateMovement_PhysicsFixedTimestep(float deltaSeconds)` | Advance horizontal position, gravity, vertical velocity, rotation, and ground collision for one physics step. |
| `void UpdateMovement_Physics(float deltaSeconds)` | Accumulate frame time, limit steps, toggle invincibility, and run fixed steps with object collisions and jump checks. |
| `void UpdateMovement_PlayerAirborneRotation(float iBasisAngle, float deltaSeconds)` | Rotate the cube in the air according to gravity direction. |
| `void UpdateMovement_PlayerGroundedRotation(float iBasisAngle, float deltaSeconds)` | Rotate toward the nearest 90-degree angle while grounded. |
| `void ResolveGroundCollision()` | Resolve contact with the ground plane for normal gravity and update grounded state. |
| `void Update_LevelProgression()` | Calculate and clamp progress percentage from position and finish X. |
| `void Update_OnEventCrashed(float deltaSeconds)` | Accumulate elapsed crash time. |
| `bool TryStartGroundJump()` | Start a normal jump only when grounded and jump input remains held; update counters and clear the ring buffer. |
| `bool TryConsumeBufferedRingInput()` | Consume a buffered held jump input once and report whether it was available. |
| `bool IsJumpInputDown() const` | Return whether Space, left mouse, or Up Arrow is held. |
| `void UpdateJumpInput()` | Track input transitions and set/clear the ring buffer when pressed/released. |
| `void OnEvent_CubePlatformCollision(AABB2 playerHitbox, AABB2 objectHitbox)` | Resolve platform landing/ceiling support or lethal overlap with the smaller collision box. |
| `void OnEvent_RingOverlap(GDObject* ring)` | Activate supported jump rings using buffered input; apply impulse, gravity change, and activation state. |
| `void OnEvent_PadOverlap(GDObject* pad)` | Activate supported jump pads automatically; apply impulse and possible gravity reversal. |
| `void OnEvent_SpeedPortalOverlap(GDObject* speedObject)` | Apply the horizontal speed factor for supported speed portal IDs. |
| `void Render() const` | Render cube texture and optional hitboxes, then call RenderUI. |
| `void Render_CubeHitboxes() const` | Draw regular, platform, and oriented cube hitboxes and orientation direction. |
| `void Render_CubeUpdateBoxes() const` | Draw a 50-unit padded update region; call is currently disabled in Render. |
| `void RenderUI() const` | Placeholder for player-specific UI rendering; currently empty. |
| `void Render_CubeTexture() const` | Draw the textured oriented cube. |
| `float CalculateNearestQuadrantDegrees(float degrees)` | Normalize an angle and return the nearest quadrant in degrees. |

### LevelHandler

**Files:** [`LevelHandler.hpp`](Code/Game/LevelHandler.hpp), [`LevelHandler.cpp`](Code/Game/LevelHandler.cpp)

Placed-object rendering and player-object collision dispatch for a level.

| Function | Description |
| --- | --- |
| `LevelHandler() = default` | Default constructor using member defaults. |
| `LevelHandler(Game* owner, int levelID, LevelProperties* levelProperties)` | Store owner, level ID, and definition, validate it, and reset object activation. |
| `~LevelHandler() = default` | Default destructor; does not own the level definition. |
| `void ResetObjectStates()` | Clear activation flags for all level objects. |
| `void Update(float deltaSeconds)` | Placeholder per-level update; currently only marks deltaSeconds unused. |
| `void Render() const` | Render objects and optionally their debug hitboxes. |
| `void RenderObjects() const` | Render defined objects within a player-centered 500-unit X/Y neighborhood. |
| `void RenderObjects_DebugHitboxes() const` | Draw color-coded transformed object hitboxes for nearby X positions. |
| `AABB2 GetObjectTextureCoords(Vec2 const& worldCenter, SpriteProperties const* spriteDefinition) const` | Compute texture bounds using the cosmetic box and world center. |
| `AABB2 GetWorldHitbox(GDObject const& object, SpriteProperties const& spriteProperties) const` | Return a world AABB from the local collision box, rotation, and flips. |
| `AABB2 GetWorldCosmeticBox(GDObject const& object, SpriteProperties const& spriteProperties) const` | Return a world AABB from the local cosmetic box, rotation, and flips. |
| `void CheckPlayerCollision(Player* player)` | Check nearby overlaps and dispatch finish, hazard, speed, ring, pad, and platform behavior; select one pad per step. |
| `Vec2 ConvertLocalPointToWorld(Vec2 const& worldCenter, Vec2 const& localPoint) const` | Convert normalized local coordinates into world coordinates relative to the object center. |
| `void AddVertsForTransformedTextureBox90(std::vector<Vertex>& verts, GDObject const& object, SpriteProperties const& spriteProperties) const` | Append textured geometry with object flips and 90-degree rotation. |
| `FloatRange GetPlayerUpdateBoundsX(Player* player) const` | Return the current player X range padded by 50 units. |
| `FloatRange GetPlayerUpdateBoundsY(Player* player) const` | Return the current player Y range padded by 50 units. |
| `FloatRange GetPlayerRenderBoundsX(Player* player) const` | Return the current player X range padded by 500 units. |
| `FloatRange GetPlayerRenderBoundsY(Player* player) const` | Return a 500-unit padded range; current implementation uses player X rather than Y. |

### LevelProperties

**Files:** [`LevelProperties.hpp`](Code/Game/LevelProperties.hpp), [`LevelProperties.cpp`](Code/Game/LevelProperties.cpp)

XML-backed level metadata and owned object records.

| Function | Description |
| --- | --- |
| `LevelProperties() = default` | Default constructor using member defaults. |
| `LevelProperties(XmlElement const& element)` | Read level source, finish position, starting speed, and music ID; parse objects. |
| `~LevelProperties()` | Delete owned GDObject records and clear the vector. |
| `void ParseObjects(XmlElement const& element)` | Parse Object children into records with ID, position, rotation, and flips. |
| `static void InitializeLevelProperties(char const* xmlFilePath)` | Load XML Level children into the static definition collection. |
| `static LevelProperties* GetByIndex(int index)` | Return definition by index or nullptr if out of range. |
| `static LevelProperties* GetByLevelName(std::string const& levelName)` | Find definition by exact source name or return nullptr. |

### GDObject

**Files:** [`GDObject.hpp`](Code/Game/GDObject.hpp), [`GDObject.cpp`](Code/Game/GDObject.cpp)

Placed object data: ID, position, rotation, flips, and activation flag.

| Function | Description |
| --- | --- |
| `GDObject() = default` | Default constructor using member defaults. |
| `GDObject(int objectID, Vec2 const& gdPosition, float rotation, bool flipX, bool flipY)` | Initialize placement data and normalize rotation into [0, 360). |
| `~GDObject() = default` | Default destructor. |

### SpriteProperties

**Files:** [`SpriteProperties.hpp`](Code/Game/SpriteProperties.hpp), [`SpriteProperties.cpp`](Code/Game/SpriteProperties.cpp)

XML-backed object sprite geometry, texture, and collision category.

| Function | Description |
| --- | --- |
| `SpriteProperties() = default` | Default constructor using member defaults. |
| `SpriteProperties(XmlElement const& element)` | Parse object ID, hitbox, cosmetic bounds, debug color, and image; classify and load sprite. |
| `~SpriteProperties()` | Destructor; currently has no custom cleanup. |
| `void LoadSpriteFromFilePath()` | Load the object texture from its configured file path. |
| `SpriteMetaData ParseMetadata(int objectID)` | Classify object ID as a supported sprite metadata category. |
| `static void InitializeSpriteProperties(char const* xmlFilePath)` | Load XML Property records into the static object-ID map. |
| `static SpriteProperties const* GetByID(int objectID)` | Find the sprite definition for an object ID or return nullptr. |

### AudioHandler

**Files:** [`AudioHandler.hpp`](Code/Game/AudioHandler.hpp), [`AudioHandler.cpp`](Code/Game/AudioHandler.cpp)

Music playback, sound effects, and volume management.

| Function | Description |
| --- | --- |
| `AudioHandler() = default` | Default constructor using member defaults. |
| `AudioHandler(Game* owner)` | Store and validate the owning Game. |
| `~AudioHandler()` | Reset active music and sound effect playback. |
| `void StartDefaultAudio()` | Start the main menu music. |
| `void PlayMusic(MusicID musicID, bool restartMusic = false)` | Play looping music by ID; avoid restarting the active track unless requested. |
| `void PlayLevelMusic(LevelProperties const* levelProperties, bool restartMusic = false)` | Play music identified by level metadata, or stop when metadata is absent. |
| `void StopMusic()` | Stop current music and clear its playback and music IDs. |
| `void PlaySoundEffect(SFX_ID soundEffectID)` | Play a non-looping sound effect by ID and store the playback handle. |
| `void PauseMusic()` | Set current music playback speed to zero. |
| `void ResumeMusic()` | Restore current music playback speed to one. |
| `void ChangeAudioState(UIGameHandlerID gameStateID)` | Select menu/level music, pause, resume, or stop music according to game state. |
| `void ResetAllAudio()` | Stop music and the tracked sound effect. |
| `void ChangeMusicVolume(float volumeAmount = 1.f)` | Clamp music volume to 0–1 and update current music playback. |
| `void ChangeSoundEffectVolume(float volumeAmount = 1.f)` | Clamp SFX volume to 0–1 and update tracked sound effect playback. |
| `void OnEvent_PlayerCrash()` | Stop music and play the crash effect. |
| `void OnEvent_PlayerComplete()` | Stop music and play the completion effect. |

### AudioProperties

**Files:** [`AudioProperties.hpp`](Code/Game/AudioProperties.hpp), [`AudioProperties.cpp`](Code/Game/AudioProperties.cpp)

XML-backed audio asset registry and ID lookup.

| Function | Description |
| --- | --- |
| `AudioProperties() = default` | Default constructor using member defaults. |
| `AudioProperties(XmlElement const& element, AudioType audioType)` | Load an audio asset and assign music or SFX metadata based on XML and type. |
| `~AudioProperties()` | Destructor; currently empty. |
| `static void InitializeAudioProperties(char const* xmlFilePath)` | Read music and SFX XML records into static ID maps. |
| `static void ShutdownAudioProperties()` | Delete definitions and clear both maps. |
| `static AudioProperties const* GetMusicDefinition(MusicID musicID)` | Find music metadata by ID. |
| `static AudioProperties const* GetSoundEffectDefinition(SFX_ID soundEffectID)` | Find sound effect metadata by ID. |
| `static SFX_ID GetSFXIDByName(std::string const& name)` | Map named effects (Play, Quit, Explode, Win) to SFX IDs. |

### UIHandler

**Files:** [`UIHandler.hpp`](Code/Game/UIHandler.hpp), [`UIHandler.cpp`](Code/Game/UIHandler.cpp)

Screen setup, interactive buttons, screen-state navigation, and HUD rendering.

| Function | Description |
| --- | --- |
| `UIHandler() = default` | Default constructor using member defaults. |
| `UIHandler(Game* owner, Camera* screenCamera, BitmapFont* font)` | Store the game, camera, and font, and create UI elements. |
| `~UIHandler()` | Destructor; currently empty. |
| `void CreateAllUIElements()` | Create the screen collection and populate each supported UI state. |
| `void CreateEachUIElementForID(UIGameHandlerID uiID)` | Build the text and buttons for one screen ID. |
| `void StartupCameraUI()` | Allocate and configure a UI orthographic camera. |
| `void SetUI(UIGameHandlerID gameHandlerID)` | Set the currently selected navigation UI state. |
| `UIAction Update(UIGameHandlerID& gameState, float deltaSeconds)` | Update buttons for the current game state and return an action. |
| `void Update_LevelSelectionUI(ActivatableButton* button)` | Handle level-selection arrow buttons and wrap selection indices. |
| `void Render(UIGameHandlerID currentState) const` | Render screen-specific UI buttons, text, and applicable gameplay information. |
| `void Render_GDCoordsUI() const` | Render FPS, cube position, grounded/gravity/collision state, and cursor debug details. |
| `void Render_GameplayStats() const` | Draw attempt count, jump count, and elapsed playtime. |
| `void Render_PlayerProgression() const` | Draw the player progress percentage. |
| `UIScreen& GetUIElementID(UIGameHandlerID screenID)` | Return mutable reference to the requested screen. |
| `UIScreen const& GetUIElementID(UIGameHandlerID screenID) const` | Return const reference to the requested screen. |

### ActivatableButton

**Files:** [`ActivatableButton.hpp`](Code/Game/ActivatableButton.hpp), [`ActivatableButton.cpp`](Code/Game/ActivatableButton.cpp)

Textured UI button, hover/click handling, and draggable volume slider behavior.

| Function | Description |
| --- | --- |
| `ActivatableButton() = default` | Default constructor. |
| `ActivatableButton(UIHandler* owner, Camera* referenceCamera, AABB2 const& buttonBox, UIAction action, BitmapFont* font, std::string const& buttonTextureName, Rgba8 const& button, Rgba8 const& textColor)` | Store owner, camera, bounds, action, font, colors, and resolve the named menu texture. |
| `~ActivatableButton()` | Destructor; currently empty. |
| `UIAction Update()` | Handle hover tint, volume slider dragging, click activation, and return UIAction. |
| `void Render() const` | Draw the tinted textured button quad. |
| `bool IsHoveringAtBox()` | Convert cursor coordinates into UI screen space and test the button bounds. |
| `UIGameHandlerID GetActivatedUIButton() const` | Return the stored UI ID; the constructor does not assign this field. |

### ButtonImageProperties

**Files:** [`ButtonImageProperties.hpp`](Code/Game/ButtonImageProperties.hpp), [`ButtonImageProperties.cpp`](Code/Game/ButtonImageProperties.cpp)

Named menu texture registry.

| Function | Description |
| --- | --- |
| `ButtonImageProperties() = default` | Default constructor using member defaults. |
| `ButtonImageProperties(XmlElement const& element)` | Parse texture name and image path and load the texture. |
| `~ButtonImageProperties()` | Destructor; currently empty. |
| `static void InitializeButtonImageProperties(char const* xmlFilePath)` | Read menu texture XML and populate the static definitions vector. |
| `static Texture* GetMenuTextureByName(std::string const& menuTextureName)` | Look up a menu texture by its configured name. |

### Supporting Structs and Enumerations

| Type | Purpose |
| --- | --- |
| `GameplayStatsOnLevel` | Stores attempt count, jump count, and elapsed level time. |
| `UIScreen` | Stores screen text vertices and button pointers. |
| `UIGameHandlerID` | Lists game and menu states. |
| `UIAction` | Lists actions dispatched by buttons or keyboard input. |
| `LevelSelection` | Defines supported selectable levels and wraparound limits. |
| `SpriteMetaData` | Defines normal, platform, hazard, pad, ring, decoration, speed, and completion object categories. |
| `AudioType` / `SFX_ID` | Identify music versus sound effects and named effect categories. |

The two structs declare no custom member functions. The enumerations are data types rather than classes with callable methods.

### GameUtils - Standalone Functions

| Function | Description |
| --- | --- |
| `AABB2 GetPlayerRegularBoundsFromPosition(Vec2 const& position)` | Return a 30-by-30 player AABB centered at the supplied position. |
| `AABB2 GetPlayerPlatformBoundsFromPosition(Vec2 const& position)` | Return the smaller 8-by-8 platform collision AABB. |
| `Vec2 ConvertTileCoordsToGDCoords(Vec2 tileCoords)` | Multiply input coordinates by 15, as used by the existing helper. |
| `AABB2 GetWorldHitboxCoordsFromSprite(AABB2 spriteHitbox, Vec2 position)` | Build world bounds by subtracting local mins and adding local maxs to position. |
| `float GetNormalizedRotation90(float rotationDegrees)` | Normalize rotation and select an available 90-degree category. |
| `Vec2 RotateLocalPointAroundCenter90(Vec2 const& localPoint, float rotationDegrees)` | Rotate a normalized local point about (0.5, 0.5). |
| `Vec2 FlipLocalPointAroundCenter(Vec2 const& localPoint, bool flipX, bool flipY)` | Mirror normalized local coordinates on enabled axes. |
| `AABB2 GetTransformedWorldAABBFromLocalBox(Vec2 const& worldCenter, AABB2 const& localBox, float rotationDegrees, bool flipX, bool flipY)` | Flip and rotate local corners, convert them to 30-unit-scale world points, and construct an enclosing AABB. |

### GameCommon - Standalone Functions

| Function | Description |
| --- | --- |
| `void DebugDrawRing(Vec2 const& center, float radius, float thickness, Rgba8 const& color)` | Draw a colored debug ring of the supplied dimensions. |
| `void DebugDrawLine(Vec2 const& start, Vec2 const& end, float thickness, Rgba8 const& color)` | Draw a colored debug line segment of the supplied thickness. |

### Main_Windows - Entry Point

| Function | Description |
| --- | --- |
| `int WINAPI WinMain(HINSTANCE applicationInstanceHandle, HINSTANCE, LPSTR commandLineString, int)` | Create App, run frames until quitting, delete App, and return to Windows. |

### Additional Configuration Headers

- `PlayerProperties.hpp`: Player speed, jump force, gravity, camera dead-zone thresholds, and interactable physics constants.
- `EngineBuildPreferences.hpp`: Game-specific engine build preferences, including enabled debug rendering.
- `GameCommon.hpp`: World and screen dimensions, world-center constants, and debug drawing declarations.
- `GameUtils.hpp`: Fixed physics timestep and GD unit constants, along with geometry helper declarations.
- `UIGameHandlerID.hpp`: Menu state, UI action, and level selection enums.

This reference describes the supplied game source and separately supplied updated visualizer source. It does not imply that every declared feature is complete or that the executable was rebuilt or tested.
