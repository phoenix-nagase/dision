#include "ovl2/ground_commands.h"

extern void groundCommandNoOp(void);
extern void placeGroundMarker(int);
extern void startGroundMarkerMove(void);
extern void appendGroundSelection(void);
extern void setGroundQuadRows(void);
extern void startMapTargetMove(void);
extern void setMapTargetPosition(void);
extern void setGroundTimer(void);
extern void groundCommandNoOp8(void);
extern void stepGroundViewFrame(void);

GroundCommandSteps groundCommandSteps = {{
    groundCommandNoOp, placeGroundMarker,
    {
        startGroundMarkerMove, appendGroundSelection, setGroundQuadRows, startMapTargetMove,
        setMapTargetPosition, setGroundTimer, groundCommandNoOp8, stepGroundViewFrame
    }
}};
