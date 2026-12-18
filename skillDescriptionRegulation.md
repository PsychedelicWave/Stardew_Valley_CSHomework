# Skill Description Regulation（技能描述规范）

本规范用于统一游戏内英文技能文本（`things.cpp` / `Growthpart.cpp`）与中文数值文档（`DungeonBalance.md`）的排版、默认约定和效果书写顺序，确保复合技能系统下新增或改动技能时展示一致、无歧义。

---

## 一、通用正文结构与排序规则（中英文一致）

### 1. 顶层段落与标点分隔

所有技能正文严格按照以下 **4 类顶层段落** 依次排列（不存在的段落直接省略）：**同一段落内各个独立部分（即每一个 `skillComponent`）之间统一使用分号（中文 `；` / 英文 `; `）隔开**，同一组件内部使用逗号与连词连接；**开启效果段落、结束段落、手动关闭段落、其他段落之间统一使用句号（中文 `。` / 英文 `. `）隔开**（英文新句首字母大写）：

1. **开启效果段落**（`effects`）：严格按组件列表与回调内部的**实际执行顺序**依次叙述，各 `skillComponent` 之间用分号隔开（施法代价如耗弹/自损生命写在该部分最前；先上减益再结算伤害的效果直接按执行顺序先写减益再写伤害，不再加注「先于本次伤害生效」）。
2. **结束段落**（`effectvanish`）：以 `技能结束时...` / `On expiration, ...` 引导，按执行顺序叙述（多个组件之间用分号隔开）。
3. **手动关闭段落**（`effectManualVanish`）：以 `手动关闭时...` / `If stopped manually, ...` 引导，按执行顺序叙述（多个组件之间用分号隔开）。
4. **其他段落**：不属于具体执行步骤的附加条件说明或特殊被动修饰（如 `Kaguya` 持有特定增益时的强化条件），放在最后直接陈述，**不加 `其他：` / `other: ` 开头**。

### 2. 独立 Buff 与绑定 Buff 的句式区分及前缀去重

不再使用 `（独立）` / `(independent)` 标签，统一通过固定前缀区分两类 Buff：

- **独立 Buff**（`addSkillStat_Timeonly`，独立倒计时、不随施法者阵亡撤回）：
  - 统一写作 **`施加 X 回合...`** / **`applies X turn(s) of ...`**；
  - 永久独立 Buff（`PERMANENT_TURNS`）写作 **`施加永久...`** / **`applies permanent ...`**。
- **绑定 Buff**（`addSkillStat_Skillonly`，随技能持续时间归零、手动关闭或施法者阵亡撤回）：
  - 统一写作 **`持续时间内...`** / **`while active, ...`**。
- **同种 Buff 前缀去重**：在同一部分内，若连续施加多个**同种 Buff**（即**持续回合数相同的独立 Buff**，或**同一部分内的多个绑定 Buff**），前缀**只说一次**：
  - 正例（同回合独立 Buff）：`施加 1 回合晕眩与沉默` / `applies 1 turn of stun and silence`；
  - 正例（不同回合独立 Buff，各自保留前缀）：`对目标施加 2 回合 15% 脆弱并施加 1 回合晕眩` / `applies 2 turns of 15% Fragile and applies 1 turn of stun`；
  - 正例（多个绑定 Buff）：`持续时间内目标攻击力 +35%、防御力 +50%、获得 30% 庇护` / `while active, those allies gain +35% ATK, +50% DEF, and 30% Protection`。

---

## 二、默认约定（中英文均适用，不再在技能描述括号内重复写明）

以下规则作为技能文案的默认省略约定，仅当某技能**打破默认约定**时才显式注明（战斗底层机制如全敌无视迷彩、充能对非脱手持续中目标无效、溅射不额外耗弹等统一见 `GameMechanics.md`，同样不在技能文案内重复赘述）：

1. **脱手约定**：持续技能在中文文档未特别注明时默认为**脱手技能**；**非脱手技能**必须在中文效果最开头注明 `非脱手技能，`（游戏内英文由技能头第 2 行自动标明 `Detached` / `Non-Detached`）。
2. **目标与自充约定**：多目标技能默认**不可重复攻击同一目标**（允许重复时显式注明「允许重复攻击」/ `repeatable`）；选择友方的技能（含技力回复）默认**可选施法者自身**（仅当使用 `SkillOtherAlly` 排除自身时写明「另 1 名友方」/ `one other ally`）。
3. **全敌与 AoE 用词区分**：无视迷彩的全敌效果统一写作「全敌」/ `all enemies`；受迷彩阻挡的普通全体 AoE 写作「全体敌人（或全体敌方）」/ `all targetable enemies（或 opponents）`；技能默认只作用于存活单位，不再重复写「存活」/ `living`。
4. **条件公式约定**：技能中的条件数值公式默认在**开启技能时快照计算一次**（不再加注「开启时计算」/ `calculated on cast`）。
5. **溅射描述与倍率约定**：溅射攻击的主目标倍率与溅射倍率默认均为 **100%**；中英文统一采用 `Gotoh Hitori` 句式，即中文 `范围 R 的[物理/法术]溅射攻击/伤害（主目标倍率 X%、溅射倍率 Y%）`、英文 `range-R [physical/arts] splash [normal attacks/damage] (X% primary, Y% splash)`，等于默认 `100%` 的倍率项省略，两项均为 `100%` 时省略括号。
6. **自损生命约定**：技能消耗或扣除施法者自身生命时，默认不会扣死（最低保留 `1` 点生命，不再加注「最低降至 1」/「不致死」/ `(non-lethal)`）。
7. **普攻治疗约定**：当技能将普通攻击转为治疗友方时，治疗量默认等于施法者的**实际攻击力**（含独立乘区与连击段数），不再在技能描述括号内注明。
8. **面板属性换算约定**：在属性复制、附伤及按某单位攻击力/防御力换算的特殊效果中，「`X%` 攻击力 / 防御力」默认指该单位的**面板攻击力 / 面板防御力**（不含独立攻击/防御乘区）；常规普攻、溅射、普攻治疗、常规技能伤害以及常规物理防御减免仍正常受对应独立乘区影响。
9. **敌方治疗约定**：敌方单位的治疗型普攻与纯治疗技能默认优先选择当前**生命比例最低**的存活己方目标；当所有可受治疗目标均处于满生命值时，敌方不会执行该次治疗普攻或释放该纯治疗技能，无需在技能描述中重复注明。
10. **敌方特殊索敌同值约定**：敌方按特定条件筛选目标且有多个目标同时满足最优条件时，**对敌方（即我方角色）的特殊索敌**默认按**普通索敌逻辑**决出目标（优先嘲讽等级最高者，同嘲讽随机）；**对同方（己方队友或编队槽位）的特殊索敌**默认**从左到右**（选编队靠左者），均无需在技能描述括号内注明。

---

## 三、游戏内英文格式（`Growthpart.cpp` + `things.cpp`）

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

多段复合 + 条件其他段（`Kaguya`）：
```text
Skill: Reply                          SP: 3/3       Duration: 1
Type: Detached                        Action: Action-Consuming
While active, caster gains Hide, and applies 2 turns of 17% Protection
to teammates currently granting caster HPRec or StunResist; immediately
deals range-1 physical splash damage (155% primary) to up to 2 enemies;
immediately restores 168 HP to up to 3 allies. If caster has HPRec or
StunResist, splash range increases by 1 and healing increases to 1.5x.
```

先上减益再打伤害的多组件技能（`Lacrymira`）：
```text
Skill: Sincerely, Maya                SP: 4/7       Duration: 4
Type: Detached                        Action: Action-Consuming
While active, all targetable enemies lose 20 ATK and 30 DEF, then caster
immediately deals 250% ATK physical and 230% ATK arts damage and applies
1 turn of silence to them; while active, caster gains +110% ATK and arts
range-1 splash normal attacks (70% splash).
```

含开启、结束、手动关闭全部段落的非脱手技能（`Gotoh Hitori`）：
```text
Skill: Guitar to Kodoku to Aoihoshi   SP: 1/5       Duration: 3
Type: Non-Detached                    Action: Action-Free
Immediately removes Hide from all enemies; applies 1 turn of +1 Mock and
35% Protection to caster; while active, all enemies lose 25% ATK and 30
RES, and caster gains +(20 + 15 * defeated enemies, up to 8)% ATK and
range-2 splash normal attacks (170% primary, 65% splash). On expiration,
caster gains 1 SP. If stopped manually, caster loses 300 HP and applies
2 turns of 40% Fragile to caster.
```

---

## 四、中文文档格式（`DungeonBalance.md`）

### 1. 表格固定列

角色技能表与敌人技能表均将核心元数据拆为独立列：

`| ... | 初始 / 所需技力 | 持续时间 | 耗动 | 效果 |`

- **持续时间**：持续技能填纯数字（如 `1`、`2`、`3`、`4`、`99`，不加「回合」）；瞬发技能（或无技能的怪物）填 `—`。
- **耗动**：填 `是` 或 `否`（不再写作「消耗行动」）。

### 2. 中文示例

- **Kaguya**（`3 / 3`，持续 `1`，耗动 `是`）：
  > 持续时间内自身获得迷彩，并对当前为自身施加了生命回复或晕眩免疫的队友施加 2 回合 17% 庇护；立即对至多 2 名敌人各造成范围 1 的物理溅射伤害（主目标倍率 155%）；立即为至多 3 名友方恢复 168 生命。若自身持有生命回复或晕眩免疫，则溅射范围 +1、治疗量提升至 1.5 倍。
- **Hikari**（`3 / 5`，持续 `3`，耗动 `是`）：
  > 持续时间内另 1 名友方与自身获得 22% 庇护；立即对全体敌人造成 2 段 215% 攻击力物理伤害并施加 1 回合晕眩，且持续时间内目标附加 15% 脆弱；持续时间内自身攻击力 +60%、普攻转为法术并变为范围 1 的溅射攻击。技能结束时为另一名获得庇护的友方回复 1 点技力。
- **Lacrymira**（`4 / 7`，持续 `4`，耗动 `是`）：
  > 持续时间内全体敌人攻击力 -20、防御力 -30，随后立即对目标造成 250% 攻击力物理与 230% 攻击力法术伤害并施加 1 回合沉默；持续时间内自身攻击力 +110%、普攻转为法术并变为范围 1 的溅射攻击（溅射倍率 70%）。
- **Gotoh Hitori**（`1 / 5`，持续 `3`，耗动 `否`）：
  > 非脱手技能，立即解除全敌的迷彩；对自身施加 1 回合 +1 嘲讽与 35% 庇护；持续时间内全敌攻击力 -25%、法抗 -30，自身攻击力 +(20 + 15 × 该波次已击杀敌人数，最多计 8 名)%、普攻变为范围 2 的溅射攻击（主目标倍率 170%、溅射倍率 65%）。技能结束时自身回复 1 点技力。手动关闭时自身损失 300 生命，并对自身施加 2 回合 40% 脆弱。
- **SynclariA**（`2 / 5`，持续 `3`，耗动 `否`）：
  > 非脱手技能，立即装填 3 发弹药，且持续时间内自身普攻可攻击 2 名目标（允许重复攻击）并变为范围 1 的溅射攻击（主目标倍率 205%、溅射倍率 135%），获得 35% 破防，自身附加 30% 脆弱且防御力 -100。技能结束时装填 1 发弹药并对自身施加 2 回合晕眩。

---

## 五、新增或修改技能时的核对项

1. `skill` 结构体字段（`firsp`、`needsp`、`last`、`hindertick`、`consumeact`）与 `effects` / `effectvanish` / `effectManualVanish` 组件列表顺序完全一致；
2. 英文 `descrip` 不重复前两行元数据，按 **开启效果段落 → 结束段落 → 手动关闭段落 → 其他段落** 排列：段落内各 `skillComponent` 之间用分号 `; ` 隔开，各顶层段落之间用句号 `. ` 隔开，其他段落不加 `other: ` 前缀，且每一部分内部严格遵循回调的实际执行顺序；
3. 独立 Buff 统一使用 `施加 X 回合...` / `applies X turn(s) of ...`（永久为 `施加永久...` / `applies permanent ...`），绑定 Buff 统一使用 `持续时间内...` / `while active, ...`，同部分内的多个同种 Buff（同持续时间独立 Buff 或多个绑定 Buff）前缀只写一次；
4. 中文文档表格的 `初始 / 所需技力`、`持续时间`、`耗动`、`效果` 与 `things.cpp` 同步更新。
