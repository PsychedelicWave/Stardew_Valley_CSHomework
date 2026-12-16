# Skill Description Regulation（技能描述规范）

本规范用于统一游戏内英文技能文本（`things.cpp` / `Growthpart.cpp`）与中文数值文档（`DungeonBalance.md`）的排版、默认约定和效果书写顺序，确保新增或改动技能时展示一致、无歧义。

---

## 一、通用正文排序规则（中英文一致）

所有技能的具体效果文案必须严格按以下 **5 段顺序** 组织（不存在的段落直接省略）：

1. **瞬发效果**：先写施法代价（耗弹、自扣生命等），再写立即结算的伤害、治疗、充能/扣技力、装弹、解控等。
2. **独立 Buff（配持续回合）**：通过 `addSkillStat_Timeonly` 施加、独立计时且不随施法者阵亡撤回的效果（如晕眩、沉默）。显式写出各自持续回合数；不再附加 `（独立）` / `(independent)` 后缀。
3. **绑定 Buff**：通过 `addSkillStat_Skillonly` 施加、持续时间内生效且随持续时间归零或施法者阵亡撤回的效果。
   - **特例标注**：若某绑定减益在代码里先于本次瞬发伤害生效（如 `Hikari` 的 15% 脆弱、`Tairitsu` 的 -15 法抗），正文仍保持 5 段大顺序，但在该绑定减益处加注 `（先于本次伤害生效）` / `(applied before the hit)`。
4. **其他**：不属于以上三类的特殊机制（如 `Anon` 本场战斗永久获得晕眩免疫）。
5. **技能结束效果**：在 `effectvanish` 中触发的效果（如过载结束自晕、结束补弹等）。

---

## 二、游戏内英文格式（`Growthpart.cpp` + `things.cpp`）

### 1. 自动对齐的两行技能头

角色详情与敌人详情统一通过 `Growthpart.cpp` 的 `printSkillHeader(const skill &sk)` 从 `skill` 字段自动生成，**不要在 `skill::descrip` 里重复写技力、持续时间、脱手或耗动信息**：

- **第 1 行**（列宽 `%-38s` + `%-14s` + 可选持续时间）：
  - `Skill: <Name>`、`SP: <firsp>/<needsp>`；
  - `sk.last > 0` 时显示纯数字 `Duration: <last>`（不加 `turn`/`turns`）；
  - `sk.last < 0` 时显示 `Duration: Permanent`；
  - `sk.last == 0`（瞬发技能）**不显示** `Duration`。
- **第 2 行**（与第 1 行左列/中列严格垂直对齐）：
  - 左列 `Type:`：`Instant`（`last == 0`）/ `Detached`（`last > 0 && hindertick`）/ `Non-Detached`（`last > 0 && !hindertick`）/ `Passive`（`last < 0`）；
  - 中列 `Action:`：`Action-Free`（`!consumeact`）或 `Action-Consuming`（`consumeact`）。
- **第 3 行起**：`skill::descrip` 由 `printSkillDescription` 按 70 列自动折行输出（全屏行宽控制在 75 列以内，避免触发 80 列终端过小保护）。

### 2. 英文示例

持续技能（`Lacrymira`）：
```text
Skill: Sincerely, Maya                SP: 0/3       Duration: 4
Type: Non-Detached                    Action: Action-Consuming
Immediately deals 250% ATK physical and 230% ATK arts damage to all
living enemies, and applies 1 turn of silence. While active, lowers
all enemies' ATK by 20 and DEF by 30; caster gains +110% ATK, arts
normal attacks, and range-1 70% splash.
```

瞬发技能（`Maya`）：
```text
Skill: Undying Macula                 SP: 2/5
Type: Instant                         Action: Action-Consuming
Spends 2 ammo to immediately deal 2 hits of 145% ATK physical damage
to one enemy and range-1 adjacent enemies. Applies 2 turns of stun to
the primary target and 1 turn of stun to splashed targets.
```

---

## 三、中文文档格式（`DungeonBalance.md`）

### 1. 表格固定列

角色技能表与敌人技能表均将核心元数据拆为独立列：

`| ... | 初始 / 所需技力 | 持续时间 | 耗动 | 效果 |`

- **持续时间**：持续技能填纯数字（如 `1`、`2`、`3`、`4`、`99`，不加「回合」）；瞬发技能（或无技能的怪物）填 `—`。
- **耗动**：填 `是` 或 `否`（不再写作「消耗行动」）。

### 2. 默认省略约定

- **脱手约定**：持续技能未特别注明时默认为**脱手技能**；**非脱手技能**必须在效果最开头注明 `非脱手技能，`。
- **目标约定**：多目标技能未特别注明时默认**不可重复攻击同一目标**（允许重复时显式注明「允许重复攻击」）；选择友方的技能默认可选施法者自身。
- **溅射约定**：溅射攻击的主目标倍率与溅射倍率未特别注明时默认均为 **100%**，且溅射不额外消耗弹药。

### 3. 中文示例

- **Lacrymira**（`0 / 3`，持续 `4`，耗动 `是`）：
  > 非脱手技能，立即对全体存活敌人造成 250% 攻击力物理与 230% 攻击力法术伤害，并施加 1 回合沉默；持续时间内全体敌人攻击力 -20、防御力 -30，自身攻击力 +110%、普攻转为法术并获得范围 1、溅射倍率 70% 的溅射攻击。
- **Hikari**（`3 / 5`，持续 `2`，耗动 `是`）：
  > 立即对全体存活敌人造成 2 段 215% 攻击力物理伤害，并施加 1 回合晕眩；持续时间内全体敌人附加 15% 脆弱（先于本次伤害生效），自身获得 22% 庇护。
- **SynclariA**（`2 / 5`，持续 `3`，耗动 `否`）：
  > 非脱手技能，立即装填 3 发弹药；持续时间内普攻可攻击 2 名目标（允许重复攻击），主目标倍率 205%、范围 1 溅射倍率 135%，自身附加 30% 脆弱且防御力 -100；技能结束时获得 1 发弹药，并施加自身 2 回合晕眩。
- **Maya**（`2 / 5`，持续 `—`，耗动 `是`）：
  > 消耗 2 发弹药，立即对 1 名敌人及范围 1 相邻敌人各造成 2 段 145% 攻击力物理伤害；对主目标施加 2 回合晕眩、对溅射目标施加 1 回合晕眩。

---

## 四、新增或修改技能时的核对项

1. `skill` 结构体字段（`firsp`、`needsp`、`last`、`hindertick`、`consumeact`）与实际回调逻辑一致；
2. 英文 `descrip` 不重复前两行元数据，且严格按 5 段顺序书写；
3. 若绑定减益先于本次伤害生效，中英文均加注说明；
4. 中文文档表格的 `初始 / 所需技力`、`持续时间`、`耗动`、`效果` 与 `things.cpp` 同步更新。
