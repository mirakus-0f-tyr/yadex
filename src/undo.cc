/*
 *	undo.cc
 *	Undo manager for level snapshots.
 */


#include "undo.h"
#include <cstring>
#include "game.h"


extern int RedrawMap;


template <class T>
static T *duplicate_buffer (const T *src, int count)
{
  if (! src || count <= 0)
    return 0;
  T *dest = (T *) GetFarMemory ((unsigned long) count * sizeof (T));
  memcpy (dest, src, count * sizeof (T));
  return dest;
}


UndoManager::LevelState::LevelState ()
  : num_things (0),
    things_data (0),
    num_linedefs (0),
    linedefs_data (0),
    num_sidedefs (0),
    sidedefs_data (0),
    num_vertices (0),
    vertices_data (0),
    num_sectors (0),
    sectors_data (0),
    behavior_size (0),
    behavior_data (0),
    made_changes (false),
    made_map_changes (false),
    things_angles_value (0),
    things_types_value (0)
{
  level_name[0] = '\0';
  level_file_name[0] = '\0';
  level_file_name_saved[0] = '\0';
}


UndoManager::LevelState::LevelState (const LevelState& other)
  : num_things (0),
    things_data (0),
    num_linedefs (0),
    linedefs_data (0),
    num_sidedefs (0),
    sidedefs_data (0),
    num_vertices (0),
    vertices_data (0),
    num_sectors (0),
    sectors_data (0),
    behavior_size (0),
    behavior_data (0),
    made_changes (false),
    made_map_changes (false),
    things_angles_value (0),
    things_types_value (0)
{
  copy_from (other);
}


UndoManager::LevelState&
UndoManager::LevelState::operator= (const LevelState& other)
{
  if (this != &other)
    {
    copy_from (other);
    }
  return *this;
}


UndoManager::LevelState::~LevelState ()
{
  free_buffers ();
}


void
UndoManager::LevelState::free_buffers ()
{
  if (things_data)
    FreeFarMemory (things_data);
  things_data = 0;

  if (linedefs_data)
    FreeFarMemory (linedefs_data);
  linedefs_data = 0;

  if (sidedefs_data)
    FreeFarMemory (sidedefs_data);
  sidedefs_data = 0;

  if (vertices_data)
    FreeFarMemory (vertices_data);
  vertices_data = 0;

  if (sectors_data)
    FreeFarMemory (sectors_data);
  sectors_data = 0;

  if (behavior_data)
    FreeFarMemory (behavior_data);
  behavior_data = 0;
  behavior_size = 0;
}


void
UndoManager::LevelState::copy_from (const LevelState& other)
{
  if (this == &other)
    return;

  free_buffers ();

  num_things    = other.num_things;
  things_data   = duplicate_buffer (other.things_data, num_things);
  num_linedefs  = other.num_linedefs;
  linedefs_data = duplicate_buffer (other.linedefs_data, num_linedefs);
  num_sidedefs  = other.num_sidedefs;
  sidedefs_data = duplicate_buffer (other.sidedefs_data, num_sidedefs);
  num_vertices  = other.num_vertices;
  vertices_data = duplicate_buffer (other.vertices_data, num_vertices);
  num_sectors   = other.num_sectors;
  sectors_data  = duplicate_buffer (other.sectors_data, num_sectors);

  behavior_size = other.behavior_size;
  if (behavior_size > 0 && other.behavior_data)
    {
    behavior_data = (u8 *) GetFarMemory ((unsigned long) behavior_size);
    memcpy (behavior_data, other.behavior_data, behavior_size);
    }
  else
    behavior_data = 0;

  made_changes         = other.made_changes;
  made_map_changes     = other.made_map_changes;
  things_angles_value  = other.things_angles_value;
  things_types_value   = other.things_types_value;
  memcpy (level_name, other.level_name, sizeof level_name);
  memcpy (level_file_name, other.level_file_name, sizeof level_file_name);
  memcpy (level_file_name_saved, other.level_file_name_saved,
    sizeof level_file_name_saved);
}


void
UndoManager::LevelState::capture_current ()
{
  free_buffers ();

  num_things    = NumThings;
  things_data   = duplicate_buffer (Things, num_things);
  num_linedefs  = NumLineDefs;
  linedefs_data = duplicate_buffer (LineDefs, num_linedefs);
  num_sidedefs  = NumSideDefs;
  sidedefs_data = duplicate_buffer (SideDefs, num_sidedefs);
  num_vertices  = NumVertices;
  vertices_data = duplicate_buffer (Vertices, num_vertices);
  num_sectors   = NumSectors;
  sectors_data  = duplicate_buffer (Sectors, num_sectors);

  if (yg_level_format == YGLF_HEXEN && BehaviorSize > 0 && Behavior)
    {
    behavior_size = BehaviorSize;
    behavior_data = (u8 *) GetFarMemory ((unsigned long) behavior_size);
    memcpy (behavior_data, Behavior, behavior_size);
    }
  else
    {
    behavior_size = 0;
    behavior_data = 0;
    }

  made_changes         = MadeChanges;
  made_map_changes     = MadeMapChanges;
  things_angles_value  = things_angles;
  things_types_value   = things_types;
  memcpy (level_name, Level_name, sizeof level_name);
  memcpy (level_file_name, Level_file_name, sizeof level_file_name);
  memcpy (level_file_name_saved, Level_file_name_saved,
    sizeof level_file_name_saved);
}


void
UndoManager::LevelState::apply () const
{
  if (Things)
    FreeFarMemory (Things);
  if (LineDefs)
    FreeFarMemory (LineDefs);
  if (SideDefs)
    FreeFarMemory (SideDefs);
  if (Vertices)
    FreeFarMemory (Vertices);
  if (Sectors)
    FreeFarMemory (Sectors);
  if (Behavior)
    FreeFarMemory (Behavior);

  NumThings   = num_things;
  Things      = duplicate_buffer (things_data, num_things);
  NumLineDefs = num_linedefs;
  LineDefs    = duplicate_buffer (linedefs_data, num_linedefs);
  NumSideDefs = num_sidedefs;
  SideDefs    = duplicate_buffer (sidedefs_data, num_sidedefs);
  NumVertices = num_vertices;
  Vertices    = duplicate_buffer (vertices_data, num_vertices);
  NumSectors  = num_sectors;
  Sectors     = duplicate_buffer (sectors_data, num_sectors);

  if (behavior_size > 0 && behavior_data)
    {
    BehaviorSize = behavior_size;
    Behavior = (u8 *) GetFarMemory ((unsigned long) behavior_size);
    memcpy (Behavior, behavior_data, behavior_size);
    }
  else
    {
    BehaviorSize = 0;
    Behavior = 0;
    }

  MadeChanges     = made_changes;
  MadeMapChanges  = made_map_changes;
  things_angles   = things_angles_value;
  things_types    = things_types_value;
  memcpy (Level_name, level_name, sizeof level_name);
  memcpy (Level_file_name, level_file_name, sizeof level_file_name);
  memcpy (Level_file_name_saved, level_file_name_saved,
    sizeof level_file_name_saved);
}


UndoManager::UndoManager ()
  : current_index (0),
    recording (false)
{
}


void
UndoManager::apply_snapshot (const LevelState& state)
{
  state.apply ();
  update_level_bounds ();
  RedrawMap = 1;
}


void
UndoManager::discard_redo_tail ()
{
  if (history.empty ())
    return;

  if (current_index + 1 < history.size ())
    history.erase (history.begin () + current_index + 1, history.end ());
}


void
UndoManager::begin_action (const char *label)
{
  recording = true;
  pending_label = label ? label : "";
}


void
UndoManager::commit_action ()
{
  if (! recording)
    return;

  LevelState snapshot;
  snapshot.capture_current ();

  discard_redo_tail ();
  history.push_back (snapshot);
  current_index = history.size () - 1;
  recording = false;
}


bool
UndoManager::undo ()
{
  if (history.empty () || current_index == 0)
    return false;

  current_index--;
  apply_snapshot (history[current_index]);
  recording = false;
  return true;
}


bool
UndoManager::redo ()
{
  if (history.empty () || current_index + 1 >= history.size ())
    return false;

  current_index++;
  apply_snapshot (history[current_index]);
  recording = false;
  return true;
}


void
UndoManager::clear_history ()
{
  history.clear ();
  current_index = 0;
  recording = false;
  pending_label.erase ();
}


static UndoManager undo_manager_singleton;


void begin_action (const char *label)
{
  undo_manager_singleton.begin_action (label);
}


void commit_action ()
{
  undo_manager_singleton.commit_action ();
}


bool undo ()
{
  return undo_manager_singleton.undo ();
}


bool redo ()
{
  return undo_manager_singleton.redo ();
}


void clear_history ()
{
  undo_manager_singleton.clear_history ();
}
