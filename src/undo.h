/*
 *	undo.h
 *	Undo manager for level snapshots.
 */


#ifndef YH_UNDO  /* DO NOT INSERT ANYTHING BEFORE THIS LINE */
#define YH_UNDO


#include <string>
#include <vector>
#include "yadex.h"
#include "levels.h"


class UndoManager
{
public:
  UndoManager ();

  void begin_action (const char *label);
  void commit_action ();
  bool undo ();
  bool redo ();
  void clear_history ();

private:
  struct LevelState
  {
    LevelState ();
    LevelState (const LevelState& other);
    LevelState& operator= (const LevelState& other);
    ~LevelState ();

    void capture_current ();
    void apply () const;
    void free_buffers ();
    void copy_from (const LevelState& other);

    int   num_things;
    TPtr  things_data;
    int   num_linedefs;
    LDPtr linedefs_data;
    int   num_sidedefs;
    SDPtr sidedefs_data;
    int   num_vertices;
    VPtr  vertices_data;
    int   num_sectors;
    SPtr  sectors_data;
    int   behavior_size;
    u8*   behavior_data;

    bool            made_changes;
    bool            made_map_changes;
    unsigned long   things_angles_value;
    unsigned long   things_types_value;
    wad_name_t      level_name;
    y_file_name_t   level_file_name;
    y_file_name_t   level_file_name_saved;
  };

  void apply_snapshot (const LevelState& state);
  void discard_redo_tail ();

  std::vector<LevelState> history;
  size_t current_index;
  bool recording;
  std::string pending_label;
};


void begin_action (const char *label);
void commit_action ();
bool undo ();
bool redo ();
void clear_history ();


#endif  /* DO NOT ADD ANYTHING AFTER THIS LINE */
