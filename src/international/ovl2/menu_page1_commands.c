#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_menu_page1.h"

extern void setMenuDrawValue(int, int);

#define PAGE menuPage1

void ignoreMenuPageCommand(MenuPageCommand *cmd)
{
}

void createMenuPageItem(MenuPageCommand *cmd)
{
    MenuPageItem *item = &PAGE->items[cmd->index];

    item->flags |= 1;
    item->command = cmd->opcode;
    item->remaining = cmd->time + 15;
    item->duration = cmd->time + 15;
    item->icon = cmd->param.value;
    item->x = (cmd->x - 128) * 128;
    item->y = -cmd->y / 10;
    item->z = (cmd->z - 128) * 128;
    item->pitch = 0;
    item->yaw = cmd->angle * 4096 / 360;
    item->roll = 0;
}

void moveMenuPageItem(MenuPageCommand *cmd)
{
    MenuPageItem *item = &PAGE->items[cmd->index];
    short x, z, dx, dz;

    item->command = cmd->opcode;
    item->remaining = cmd->param.value;
    item->duration = cmd->param.value;
    x = (cmd->x - 128) * 128;
    z = (cmd->z - 128) * 128;
    dx = x - item->x;
    dz = z - item->z;
    item->yaw = ratan2(x - item->x, z - item->z);
    item->speed = SquareRoot0(dx * dx + dz * dz) / cmd->param.value;
}

void appendMenuPageObject(MenuPageCommand *cmd)
{
    MenuPageObject *obj = &PAGE->objects[PAGE->objectCount];

    obj->flags |= 7;
    if (!(PAGE->flags & 2))
        playGameSample(100);
    obj->value = cmd->param.bytes[0];
    obj->itemIndex = cmd->index;
    setMenuDrawValue(PAGE->objectCount + 1, obj->value);
    PAGE->objectCount++;
    if (PAGE->objectCount >= 2)
        obj[-1].flags |= 8;
    if (PAGE->objectCount >= 3)
        obj[-2].flags |= 16;
}

void moveMenuPageOrigin(MenuPageCommand *cmd)
{
    int dx, dz;

    PAGE->moveFrames = cmd->param.value;
    dx = (cmd->x - 128) * 128 - PAGE->x;
    dz = (cmd->z - 128) * 128 - PAGE->z;
    PAGE->moveSpeed = SquareRoot0(dx * dx + dz * dz) / PAGE->moveFrames;
    PAGE->heading = ratan2(dx, dz);
}

void setMenuPageOrigin(MenuPageCommand *cmd)
{
    PAGE->x = (cmd->x - 128) * 128;
    PAGE->y = 0;
    PAGE->z = (cmd->z - 128) * 128;
}

void setMenuPageTarget(MenuPageCommand *cmd)
{
    PAGE->targetX = (cmd->x - 128) * 128;
    PAGE->targetY = -300;
    PAGE->targetZ = (cmd->z - 128) * 128;
    PAGE->targetTime = cmd->param.value;
}

void (*menuPageCommands[8])(MenuPageCommand *) = {
    ignoreMenuPageCommand, createMenuPageItem, moveMenuPageItem, appendMenuPageObject,
    ignoreMenuPageCommand, moveMenuPageOrigin, setMenuPageOrigin, setMenuPageTarget,
};
