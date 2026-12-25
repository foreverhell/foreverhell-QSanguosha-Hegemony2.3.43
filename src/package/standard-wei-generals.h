/********************************************************************
    Copyright (c) 2013-2015 - Mogara

    This file is part of QSanguosha-Hegemony.

    This game is free software; you can redistribute it and/or
    modify it under the terms of the GNU General Public License as
    published by the Free Software Foundation; either version 3.0
    of the License, or (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    General Public License for more details.

    See the LICENSE file for more details.

    Mogara
    *********************************************************************/

#ifndef _STANDARD_WEI_H
#define _STANDARD_WEI_H

#include "standard-package.h"
#include "card.h"

// class TuxiCard : public SkillCard
// {
//     Q_OBJECT
// 
// public:
//     Q_INVOKABLE TuxiCard();
//     virtual bool targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const;
//     virtual void use(Room *room, ServerPlayer *source, QList<ServerPlayer *> &targets) const;
// };

class HuibianCard : public SkillCard
{
    Q_OBJECT

public:
    Q_INVOKABLE HuibianCard();
    bool targetFilter(const QList<const Player *> &targets, const Player *target, const Player *self) const override;
    bool targetsFeasible(const QList<const Player *> &targets, const Player *self) const override;
    const Card *validate(CardUseStruct &use) const override;
    void onUse(Room *room, const CardUseStruct &use) const override;
    void use(Room *room, ServerPlayer *source, QList<ServerPlayer *> &targets) const override;

private:
    QString damage_target;
};

class ShensuCard : public SkillCard
{
    Q_OBJECT

public:
    Q_INVOKABLE ShensuCard();

    virtual bool targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const;
    virtual void use(Room *room, ServerPlayer *source, QList<ServerPlayer *> &targets) const;
};

class QiaobianAskCard : public SkillCard
{
    Q_OBJECT

public:
    Q_INVOKABLE QiaobianAskCard();

    virtual bool targetsFeasible(const QList<const Player *> &targets, const Player *Self) const;
    virtual bool targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const;
    virtual void onUse(Room *room, const CardUseStruct &use) const;
    virtual void onEffect(const CardEffectStruct &effect) const;
};

class QiangxiCard : public SkillCard
{
    Q_OBJECT

public:
    Q_INVOKABLE QiangxiCard();

    virtual bool targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const;
    virtual void extraCost(Room *room, const CardUseStruct &card_use) const;
    virtual void onEffect(const CardEffectStruct &effect) const;
};

class QuhuCard : public SkillCard
{
    Q_OBJECT

public:
    Q_INVOKABLE QuhuCard();

    virtual bool targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const;
    virtual void extraCost(Room *room, const CardUseStruct &card_use) const;
    virtual void onEffect(const CardEffectStruct &effect) const;
};

#endif

