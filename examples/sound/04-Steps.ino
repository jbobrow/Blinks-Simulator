/*
 * Steps
 *
 * Double-click a Bloop to make it the start: it's a red C. Every Bloop
 * touching it is one step up the scale, the ones touching those are two
 * steps up, and so on: C, D, E, F, G, A, B, then C again, an octave higher.
 * Each note has its own color, the same in every octave.
 *
 * Hold a Bloop's button to hear its note. Double-click the end of a line
 * to play a scale along it, or the middle to hear the same notes going
 * out both ways.
 *
 * Each Bloop sends one number on its faces: which double-click it heard
 * about (its stamp, 0 to 3) and how many steps it is from that start.
 */

const Note SCALE[] = { NOTE_C, NOTE_D, NOTE_E, NOTE_F, NOTE_G, NOTE_A, NOTE_B };
const Color COLORS[] = { RED, ORANGE, YELLOW, GREEN, CYAN, BLUE, MAGENTA };

#define FAR 15        // no start within reach

byte stamp = 0;       // which double-click this Bloop follows
byte steps = FAR;     // how far it is from that double-click
bool start = false;   // this Bloop was double-clicked

// Is stamp a newer than stamp b? They count 0, 1, 2, 3, 0, ... so one or
// two ahead is newer, and three ahead is really one behind.
bool newer(byte a, byte b) {
  byte ahead = (a - b) & 3;
  return ahead == 1 || ahead == 2;
}

void setup() {
}

void loop() {
  // A newer double-click somewhere else: follow it
  FOREACH_FACE(f) {
    if (!isValueReceivedOnFaceExpired(f)) {
      byte value = getLastValueReceivedOnFace(f);
      if (newer(value >> 4, stamp) && (value & 15) < FAR) {
        stamp = value >> 4;
        start = false;
      }
    }
  }

  // Double-clicked: a stamp newer than any around, and steps start here
  if (buttonDoubleClicked()) {
    FOREACH_FACE(f) {
      if (!isValueReceivedOnFaceExpired(f) && newer(getLastValueReceivedOnFace(f) >> 4, stamp)) {
        stamp = getLastValueReceivedOnFace(f) >> 4;
      }
    }
    stamp = (stamp + 1) & 3;
    start = true;
  }

  // One step more than the closest neighbor that follows the same double-click
  if (start) {
    steps = 0;
  } else {
    steps = FAR;
    FOREACH_FACE(f) {
      if (!isValueReceivedOnFaceExpired(f)) {
        byte value = getLastValueReceivedOnFace(f);
        if (value >> 4 == stamp && (value & 15) + 1 < steps) steps = (value & 15) + 1;
      }
    }
  }
  setValueSentOnAllFaces(stamp << 4 | steps);

  if (steps == FAR) {
    // not part of a scale yet: double-click one
    setColor(dim(WHITE, 30));
    setNote(QUIET);
    return;
  }

  byte degree = steps % 7;                                // which note of the scale
  Note note = noteUp(SCALE[degree], 12 * (steps / 7));    // up an octave every 7 steps
  setColor(dim(COLORS[degree], buttonDown() ? 255 : 110));
  if (start) setColorOnFace(WHITE, 0);

  if (buttonDown()) {
    setNote(note);
  } else {
    setNote(QUIET);
  }
}
