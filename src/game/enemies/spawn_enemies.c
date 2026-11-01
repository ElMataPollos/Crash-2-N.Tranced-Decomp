#include "game/enemies/enemy_ctrl.h"
#include "game/level/spawners.h"
#include "game/level/level.h"
#include "engine/audio/audio.h"
#include "globals.h"

#define SFX_SEAL_SPAWN 0x22

static inline void SetPartKind(struct sprite *part, s32 value)
{
    part->kind = value;
}

static inline void SetAnims(struct enemy_ctrl *hdr, const s32 *anims)
{
    hdr->anims = anims;
}

static inline void AndFlags(struct sprite *part, s32 mask)
{
    part->f.flags &= mask;
}

static inline void SetHitBox(struct enemy_ctrl *hdr, s32 l, s32 t, s32 r, s32 b)
{
    hdr->boxL = l;
    hdr->boxR = r;
    hdr->boxT = t;
    hdr->boxB = b;
}

static inline void SetAttackCycle(struct enemy_ctrl *hdr, s32 idleTime, s32 attackTime, s32 cycleOffset)
{
    hdr->idleTime = idleTime;
    hdr->attackTime = attackTime;
    hdr->cycleOffset = cycleOffset;
}

static inline void SetWave(struct enemy_ctrl *hdr, s32 period, s32 phase, s32 amplitude)
{
    hdr->period = period;
    hdr->phase = phase;
    hdr->amplitude = amplitude;
}

static inline void SetShotTiming(struct enemy_ctrl *hdr, s32 period, s32 phase)
{
    hdr->shotPeriod = period;
    hdr->shotPhase = phase;
}

static inline void SetMirror(struct sprite *part, const struct entity_params *rec)
{
    part->mirrorFlags.mirrorX = (rec->flags >> ENTITY_PARAMS_BIT_FLIP_X ^ 1) & 1;
    part->mirrorFlags.mirrorY = TEST_BIT_SHR(rec->flags, ENTITY_PARAMS_BIT_FLIP_Y);
}

static inline void SetMirrorX(union sprite_mirror_flags *bits, u8 value)
{
    bits->mirrorX = value;
}

void SpawnLizard(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 13);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_LIZARD;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    Sprite_StartAnim((struct sprite *)part, 0);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL);
    EnemyCtrl_SetRangeX(hdr, rec2->p.patrol.rangeX);
}

void SpawnVulture(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 11);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_VULTURE;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_SWOOP);
    hdr->anims = gVultureAnimMap;
    SetHitBox(hdr, 0, 0, 100, 50);
}

void SpawnVenusFlytrap(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 10);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_VENUS_FLYTRAP;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    Sprite_StartAnim((struct sprite *)part, 1);
    part->kind = EVENT_HIT_BITE;
    EnemyCtrl_SetState(hdr, ENEMY_STATE_TRIGGER);
    hdr->anims = gVenusFlytrapAnimMap;
    SetHitBox(hdr, 0, -20, 45, 20);
}

void SpawnPatrollingJungleEnemy(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 14);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_PATROLLING_JUNGLE_ENEMY;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL);
    EnemyCtrl_SetRangeX(hdr, rec2->p.patrol.rangeX);
}

void SpawnBlowgunTribesman(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;
    s32 mid;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 12);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_BLOWGUN_TRIBESMAN;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    SetAnims(hdr, gBlowgunTribesmanAnimMap);
    SetAttackCycle(hdr, rec2->p.cycle.idleTime, rec2->p.cycle.attackTime, rec2->p.cycle.cycleOffset);
    mid = (rec2->p.cycle.idleTime + rec2->p.cycle.attackTime) / 2;
    SetShotTiming(hdr, mid, rec2->p.cycle.cycleOffset + mid / 4);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_ATTACK_SHOOT);
}

void SpawnPenguin(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 15);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_PENGUIN;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    Sprite_StartAnim((struct sprite *)part, 0);
    SetAnims(hdr, gPenguinAnimMap);
    SetAttackCycle(hdr, rec2->p.rangeAttackFirst.idleTime, rec2->p.rangeAttackFirst.attackTime,
                   rec2->p.rangeAttackFirst.cycleOffset);
    EnemyCtrl_SetRangeX(hdr, rec2->p.rangeAttackFirst.rangeX);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL_ATTACK);
}

void SpawnSeal(u32 id, u16 x, u16 y, u16 param)
{
    struct ground_sprite *part = GroundSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 17);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, (struct moving_sprite *)part);
    hdr->kind = ENEMY_KIND_SEAL;
    Sprite_StartAnim((struct sprite *)part, 0);
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, (struct moving_sprite *)part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    part->f.flags |= ENTITY_FLAG_ALWAYS_ACTIVE;
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_FALL);
    PlaySfx(SFX_SEAL_SPAWN, 0x100);
}

void SpawnPolarBear(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 16);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_POLAR_BEAR;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    part->kind = EVENT_HIT_BITE;
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL);
    EnemyCtrl_SetRangeX(hdr, rec2->p.patrol.rangeX);
}

void SpawnPufferfish(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 5);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_PUFFERFISH;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    Sprite_StartAnim((struct sprite *)part, 2);
    part->kind = EVENT_HIT_PUFFERFISH;
    SetAnims(hdr, gPufferfishAnimMap);
    SetAttackCycle(hdr, rec2->p.cycle.idleTime, rec2->p.cycle.attackTime, rec2->p.cycle.cycleOffset);
    SetWave(hdr, rec2->p.cycle.wavePeriod, rec2->p.cycle.wavePhase, rec2->p.cycle.waveAmplitude);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_ATTACK_OSCILLATE);
}

void SpawnShark(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 4);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_SHARK;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    part->kind = EVENT_HIT_BITE;
    SetAnims(hdr, gSharkAnimMap);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL_HOME_Y);
    EnemyCtrl_SetRangeX(hdr, rec2->p.rangeHomingY.rangeX);
    EnemyCtrl_SetRangeYSpeed(hdr, rec2->p.rangeHomingY.rangeY, rec2->p.rangeHomingY.speedY, rec2->p.rangeHomingY.accelY);
}

void SpawnMorayEel(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    s32 f;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 3);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_MORAY_EEL;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    Sprite_StartAnim((struct sprite *)part, 0);

    f = part->mirrorFlags.mirrorX;
    Sprite_SetFlipX((struct sprite *)part, !f);
    part->kind = EVENT_HIT_BITE;
    EnemyCtrl_SetState(hdr, ENEMY_STATE_STILL);
}

void SpawnElectricEel(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 8);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_ELECTRIC_EEL;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    part->kind = EVENT_HIT_ELECTRIC;
    SetAnims(hdr, gElectricEelAnimMap);
    SetAttackCycle(hdr, rec2->p.rangeCycle.idleTime, rec2->p.rangeCycle.attackTime, rec2->p.rangeCycle.cycleOffset);
    EnemyCtrl_SetRangeX(hdr, rec2->p.rangeCycle.rangeX);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL_ATTACK);
}

void SpawnSquid(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 7);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_SQUID;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    hdr->anims = gSquidAnimMap;
    EnemyCtrl_SetState(hdr, ENEMY_STATE_FLIP_CYCLE);
}

void SpawnJellyfish(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 9);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_JELLYFISH;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_BOB);
    SetWave(hdr, rec2->p.wave.period, rec2->p.wave.phase, rec2->p.wave.amplitude);
}

void SpawnLaserBarrier(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    s32 f;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 25);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_LASER_BARRIER;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);

    f = part->mirrorFlags.mirrorX;
    part->mirrorFlags.mirrorX = (f == 0);
    SetPartKind((struct sprite *)part, 2);
    AndFlags((struct sprite *)part, ~ENTITY_FLAG_VULNERABLE);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_STILL);
}

void SpawnStationarySpaceEnemy(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 27);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_STATIONARY_SPACE_ENEMY;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    SetAnims(hdr, gStationarySpaceEnemyAnimMap);
    SetAttackCycle(hdr, rec2->p.attackFirst.idleTime, rec2->p.attackFirst.attackTime, rec2->p.attackFirst.cycleOffset);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_ATTACK_CYCLE);
}

void SpawnPatrollingSpaceEnemy(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 24);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_PATROLLING_SPACE_ENEMY;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    SetAnims(hdr, gPatrollingSpaceEnemyAnimMap);
    SetAttackCycle(hdr, rec2->p.rangeCycle.idleTime, rec2->p.rangeCycle.attackTime, rec2->p.rangeCycle.cycleOffset);
    EnemyCtrl_SetRangeX(hdr, rec2->p.rangeCycle.rangeX);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL_ATTACK);
}

void SpawnSaucerLabAssistant(u32 id, u16 x, u16 y, u16 param)
{
    u16 raisedY = y - 0x28;
    struct moving_sprite *part = MovingSprite_Create(id, x, raisedY, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 29);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_SAUCER_LAB_ASSISTANT;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    SetAnims(hdr, gSaucerLabAssistantAnimMap);
    SetAttackCycle(hdr, 0x78, 0x5a, rec2->p.cycle.cycleOffset);
    EnemyCtrl_SetRangeX(hdr, 0x28);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_SAUCER);
}

void SpawnPistonCrusher(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 26);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_PISTON_CRUSHER;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    SetPartKind((struct sprite *)part, 0xa);
    AndFlags((struct sprite *)part, ~ENTITY_FLAG_VULNERABLE);
    SetAnims(hdr, gCrusherAnimMap);
    SetAttackCycle(hdr, rec2->p.cycle.idleTime, rec2->p.cycle.attackTime, rec2->p.cycle.cycleOffset);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_ATTACK_CYCLE);
}

void SpawnFlamethrowerLabAssistant(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;
    u8 f;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 23);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_FLAMETHROWER_LAB_ASSISTANT;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    f = part->mirrorFlags.mirrorX;
    SetMirrorX(&part->mirrorFlags, !f);
    SetPartKind((struct sprite *)part, 1);
    SetAnims(hdr, gFlamethrowerLabAssistantAnimMap);
    SetAttackCycle(hdr, rec2->p.attackFirst.idleTime, rec2->p.attackFirst.attackTime, rec2->p.attackFirst.cycleOffset);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_ATTACK_CYCLE);
}

void SpawnHomingSewerEnemy(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 22);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_HOMING_SEWER_ENEMY;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_HOME_X_OSCILLATE);
    EnemyCtrl_SetRangeXSpeed(hdr, rec2->p.homingX.rangeX, rec2->p.homingX.speedX, rec2->p.homingX.accelX);
    SetWave(hdr, 0x80, 0, 0x14);
}

void SpawnPatrollingSewerEnemy(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 20);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_PATROLLING_SEWER_ENEMY;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    SetAnims(hdr, gPatrollingSewerEnemyAnimMap);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL);
    EnemyCtrl_SetRangeX(hdr, rec2->p.patrol.rangeX);
}

void SpawnRat(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 21);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_RAT;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_PATROL);
    EnemyCtrl_SetRangeX(hdr, rec2->p.patrol.rangeX);
}

void SpawnFrog(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 19);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_FROG;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    part->kind = EVENT_HIT_FROG;
    hdr->anims = gPatrollingSewerEnemyAnimMap;
    EnemyCtrl_SetState(hdr, ENEMY_STATE_HOP);
}

void SpawnSeaMine(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 6);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_SEA_MINE;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    part->kind = EVENT_HIT_EXPLOSION;
    EnemyCtrl_SetState(hdr, ENEMY_STATE_HOME);
    EnemyCtrl_SetRangeXSpeed(hdr, rec2->p.homingXY.rangeX, rec2->p.homingXY.speedX, rec2->p.homingXY.accelX);
    EnemyCtrl_SetRangeYSpeed(hdr, rec2->p.homingXY.rangeY, rec2->p.homingXY.speedY, rec2->p.homingXY.accelY);
}

void SpawnWoodenCrusher(u32 id, u16 x, u16 y, u16 param)
{
    struct moving_sprite *part = MovingSprite_Create(id, x, y, param);
    struct enemy_ctrl *hdr;
    const struct entity_params *rec2;

    part->bank = SpriteBankSet_Bank(gSpriteBankSet, 18);
    part->palette = Sprite_GetAnimPaletteSlot((struct sprite *)part);
    hdr = CreateEnemyCtrl();
    EnemyCtrl_Attach(hdr, part);
    hdr->kind = ENEMY_KIND_WOODEN_CRUSHER;
    part->mover = (struct ctrl *)hdr;
    EnemyCtrl_Attach(hdr, part);
    SetPartKind((struct sprite *)part, 1);
    part->f.flags &= ~ENTITY_FLAG_COLLIDES;
    SetMirror((struct sprite *)part, EntityParams(param));
    CollidableList_Add(CollidableList(), (struct collidable_entity *)part);
    SetAnims(hdr, gEnemyDefaultAnimMap);
    rec2 = EntityParams(param);
    part->kind = EVENT_HIT_CRUSH;
    AndFlags((struct sprite *)part, ~ENTITY_FLAG_VULNERABLE);
    hdr->anims = gCrusherAnimMap;
    SetAttackCycle(hdr, rec2->p.cycle.idleTime, rec2->p.cycle.attackTime, rec2->p.cycle.cycleOffset);
    EnemyCtrl_SetState(hdr, ENEMY_STATE_ATTACK_CYCLE);
}
