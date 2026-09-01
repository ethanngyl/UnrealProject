"""SpaceStationCoop — builds the grey-box test map.

Run from inside the Unreal editor (Python plugin must be enabled, it is in
the .uproject): Tools -> Execute Python Script... -> pick this file. Or in
the Output Log's Python console:  py "<repo>/Scripts/build_greybox_map.py"

Creates /Game/FirstPerson/Maps/GreyBoxMap containing one SSGreyBoxRoom,
four PlayerStarts, one generator and five pickup items, then saves it.
Refuses to touch an existing GreyBoxMap so it never clobbers manual edits.
"""

import unreal

LEVEL_PATH = "/Game/FirstPerson/Maps/GreyBoxMap"

ROOM_CLASS = "/Script/Space.SSGreyBoxRoom"
GENERATOR_CLASS = "/Script/Space.SSGenerator"
ITEM_CLASS = "/Script/Space.SSItem"

PLAYER_START_SPOTS = [(-400, -400), (-400, 400), (400, -400), (400, 400)]
ITEM_SPOTS = [(200, 0), (-200, 150), (0, -300), (350, 250), (-350, -150)]
GENERATOR_SPOT = (800, 0)


def build():
    level_editor = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

    if unreal.EditorAssetLibrary.does_asset_exist(LEVEL_PATH):
        unreal.log_error(
            "GreyBoxMap already exists. Delete it in the Content Browser "
            "(FirstPerson/Maps) first if you want this script to rebuild it."
        )
        return

    if not level_editor.new_level(LEVEL_PATH):
        unreal.log_error("Could not create level at " + LEVEL_PATH)
        return

    def spawn(cls_path_or_class, x, y, z):
        cls = cls_path_or_class
        if isinstance(cls, str):
            cls = unreal.load_class(None, cls)
        if cls is None:
            unreal.log_error("Missing class: %s" % cls_path_or_class)
            return None
        return actors.spawn_actor_from_class(cls, unreal.Vector(x, y, z))

    spawn(ROOM_CLASS, 0, 0, 0)

    for x, y in PLAYER_START_SPOTS:
        spawn(unreal.PlayerStart, x, y, 120)

    spawn(GENERATOR_CLASS, GENERATOR_SPOT[0], GENERATOR_SPOT[1], 0)

    for x, y in ITEM_SPOTS:
        spawn(ITEM_CLASS, x, y, 60)

    if level_editor.save_current_level():
        unreal.log("GreyBoxMap built and saved. Press Play (4 players, listen server).")
    else:
        unreal.log_error("Level built but saving failed - use File > Save Current Level.")


build()
