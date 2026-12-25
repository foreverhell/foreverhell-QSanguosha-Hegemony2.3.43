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

#include "standard-wei-generals.h"
#include "skill.h"
#include "engine.h"
#include "standard-basics.h"
#include "standard-tricks.h"
#include "client.h"
#include "settings.h"
#include "roomthread.h"

class Jianxiong : public MasochismSkill
{
public:
    Jianxiong() : MasochismSkill("jianxiong")
    {
        frequency = Frequent;
    }

    virtual QStringList triggerable(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer * &) const
    {
        if (MasochismSkill::triggerable(player)) {
            DamageStruct damage = data.value<DamageStruct>();
            const Card *card = damage.card;
            if (damage.card == NULL)
                return QStringList();

            QList<int> table_cardids = room->getCardIdsOnTable(card);

            return (table_cardids.length() != 0 && card->getSubcards() == table_cardids) ? QStringList(objectName()) : QStringList();
        }
        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        if (player->askForSkillInvoke(this, data)) {
            room->broadcastSkillInvoke(objectName(), player);
            return true;
        }
        return false;
    }

    virtual void onDamaged(ServerPlayer *player, const DamageStruct &damage) const
    {
        player->obtainCard(damage.card);
    }
};

class Fankui : public MasochismSkill
{
public:
    Fankui() : MasochismSkill("fankui")
    {
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *simayi, QVariant &data, ServerPlayer * &) const
    {
        if (MasochismSkill::triggerable(simayi)) {
            ServerPlayer *from = data.value<DamageStruct>().from;
            return (from && simayi->canGetCard(from, "he")) ? QStringList(objectName()) : QStringList();
        }
        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *simayi, QVariant &data, ServerPlayer *) const
    {
        DamageStruct damage = data.value<DamageStruct>();
        if (!damage.from->isNude() && simayi->askForSkillInvoke(this, data)) {
            room->broadcastSkillInvoke(objectName(), simayi);
            room->doAnimate(QSanProtocol::S_ANIMATE_INDICATE, simayi->objectName(), damage.from->objectName());
            return true;
        }
        return false;
    }

    virtual void onDamaged(ServerPlayer *simayi, const DamageStruct &damage) const
    {
        Room *room = simayi->getRoom();
        int card_id = room->askForCardChosen(simayi, damage.from, "he", objectName(), false, Card::MethodGet);
        CardMoveReason reason(CardMoveReason::S_REASON_EXTRACTION, simayi->objectName());
        room->obtainCard(simayi, Sanguosha->getCard(card_id), reason, false);
    }
};

class Guicai : public TriggerSkill
{
public:
    Guicai() : TriggerSkill("guicai")
    {
        events << AskForRetrial;
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *player, QVariant &, ServerPlayer * &) const
    {
        if (!TriggerSkill::triggerable(player)) return QStringList();
        if (player->isKongcheng() && player->getHandPile().isEmpty())
            return QStringList();
        return QStringList(objectName());
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        JudgeStruct *judge = data.value<JudgeStruct *>();

        QStringList prompt_list;
        prompt_list << "@guicai-card" << judge->who->objectName()
            << objectName() << judge->reason << QString::number(judge->card->getEffectiveId());
        QString prompt = prompt_list.join(":");

        const Card *card = room->askForCard(player, ".", prompt, data, Card::MethodResponse, judge->who, true);

        if (card) {
            room->broadcastSkillInvoke(objectName(), player);
            room->retrial(card, player, judge, objectName());
            return true;
        }
        return false;
    }

    virtual bool effect(TriggerEvent, Room *, ServerPlayer *, QVariant &data, ServerPlayer *) const
    {
        JudgeStruct *judge = data.value<JudgeStruct *>();
        judge->updateResult();
        return false;
    }
};

class Ganglie : public MasochismSkill
{
public:
    Ganglie() : MasochismSkill("ganglie")
    {
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        if (player->askForSkillInvoke(this, data)) {
            DamageStruct damage = data.value<DamageStruct>();
            if (damage.from != NULL)
                room->doAnimate(QSanProtocol::S_ANIMATE_INDICATE, player->objectName(), damage.from->objectName());
            room->broadcastSkillInvoke(objectName(), player);
            return true;
        }
        return false;
    }

    virtual void onDamaged(ServerPlayer *xiahou, const DamageStruct &damage) const
    {
        ServerPlayer *from = damage.from;
        Room *room = xiahou->getRoom();

        JudgeStruct judge;
        judge.pattern = ".|heart";
        judge.good = false;
        judge.reason = objectName();
        judge.who = xiahou;

        room->judge(judge);
        if (!from || from->isDead()) return;
        if (judge.isGood()) {
            if (from->getHandcardNum() < 2 || !room->askForDiscard(from, objectName(), 2, 2, true))
                room->damage(DamageStruct(objectName(), xiahou, from));
        }
    }
};

// TuxiCard::TuxiCard()
// {
// }
// 
// bool TuxiCard::targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const
// {
//     if (targets.length() >= 2 || to_select == Self)
//         return false;
// 
//     return !to_select->isKongcheng();
// }
// 
// void TuxiCard::use(Room *, ServerPlayer *source, QList<ServerPlayer *> &targets) const
// {
//     QVariantList target_list;
//     foreach (ServerPlayer *target, targets) {
//         target_list << QVariant::fromValue(target);
//     }
// 
//     source->tag["tuxi_invoke"] = target_list;
//     source->setFlags("tuxi");
// }

// class TuxiViewAsSkill : public ZeroCardViewAsSkill
// {
// public:
//     TuxiViewAsSkill() : ZeroCardViewAsSkill("tuxi")
//     {
//         response_pattern = "@@tuxi";
//     }
// 
//     virtual const Card *viewAs() const
//     {
//         return new TuxiCard;
//     }
// };

class Tuxi : public PhaseChangeSkill
{
public:
    Tuxi() : PhaseChangeSkill("tuxi")
    {
        //view_as_skill = new TuxiViewAsSkill;
    }

    virtual bool canPreshow() const
    {
        return true;
    }

    virtual QStringList triggerable(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer * &) const
    {
        if (!PhaseChangeSkill::triggerable(player))
            return QStringList();

        if (player->getPhase() == Player::Draw) {
            bool can_invoke = false;
            QList<ServerPlayer *> other_players = room->getOtherPlayers(player);
            foreach (ServerPlayer *player, other_players) {
                if (!player->isKongcheng()) {
                    can_invoke = true;
                    break;
                }
            }

            return can_invoke ? QStringList(objectName()) : QStringList();
        }
        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const
    {
        //         room->askForUseCard(player, "@@tuxi", "@tuxi-card");
        //         if (player->hasFlag("tuxi") && player->tag.contains("tuxi_invoke"))
        //             return true;
        QList<ServerPlayer *> to_choose;
        foreach(ServerPlayer *p, room->getOtherPlayers(player)) {
            if (player->canGetCard(p, "h"))
                to_choose << p;
        }

        QList<ServerPlayer *> choosees = room->askForPlayersChosen(player, to_choose, objectName(), 0, 2, "@tuxi-card", true);
        if (choosees.length() > 0) {
            room->sortByActionOrder(choosees);
            player->tag["tuxi_invoke"] = QVariant::fromValue(choosees);
            room->broadcastSkillInvoke(objectName(), player);
            return true;
        }

        return false;
    }

    virtual bool onPhaseChange(ServerPlayer *source) const
    {
        QList<ServerPlayer *> targets = source->tag["tuxi_invoke"].value<QList<ServerPlayer *> >();
        source->tag.remove("tuxi_invoke");

        Room *room = source->getRoom();

        foreach (ServerPlayer *target, targets) {
            if (!source->canGetCard(target, "h")) continue;
            int card_id = room->askForCardChosen(source, target, "h", "tuxi", false, Card::MethodGet);
            CardMoveReason reason(CardMoveReason::S_REASON_EXTRACTION, source->objectName());
            room->obtainCard(source, Sanguosha->getCard(card_id), reason, false);
        }

        return true;
    }
};

class Luoyi : public TriggerSkill
{
public:
    Luoyi() : TriggerSkill("luoyi")
    {
        events << DrawNCards << PreCardUsed;
    }

    virtual QStringList triggerable(TriggerEvent triggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer * &) const
    {
        if (triggerEvent == DrawNCards) {
            if (TriggerSkill::triggerable(player))
                return QStringList(objectName());
        } else {
            if (player != NULL && player->isAlive() && player->hasFlag("luoyi")) {
                CardUseStruct use = data.value<CardUseStruct>();
                if (use.card != NULL && (use.card->isKindOf("Slash") || use.card->isKindOf("Duel"))) {
                    room->setCardFlag(use.card, objectName());
                }
            }
        }
        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        if (player->askForSkillInvoke(this)) {
            data = data.toInt() - 1;
            room->broadcastSkillInvoke(objectName(), 2, player);
            return true;
        }
        return false;
    }

    virtual bool effect(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const
    {
        room->setPlayerFlag(player, objectName());

        return false;
    }
};

class LuoyiDamage : public TriggerSkill
{
public:
    LuoyiDamage() : TriggerSkill("#luoyi-damage")
    {
        events << DamageCaused;
        frequency = Skill::Compulsory;
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *player, QVariant &data, ServerPlayer * &) const
    {
        if (player != NULL && player->isAlive() && player->hasFlag("luoyi")) {
            DamageStruct damage = data.value<DamageStruct>();
            if (damage.card != NULL && damage.card->hasFlag("luoyi") && !damage.chain && !damage.transfer && damage.by_user) {
                return QStringList(objectName());
            }
        }
        return QStringList();
    }

    virtual bool effect(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        room->broadcastSkillInvoke("luoyi", 1, player);
        DamageStruct damage = data.value<DamageStruct>();
        LogMessage log;
        log.type = "#LuoyiBuff";
        log.from = player;
        log.to << damage.to;
        log.arg = QString::number(damage.damage);
        log.arg2 = QString::number(++damage.damage);
        room->sendLog(log);

        data = QVariant::fromValue(damage);

        return false;
    }
};

class Tiandu : public TriggerSkill
{
public:
    Tiandu() : TriggerSkill("tiandu")
    {
        frequency = Frequent;
        events << FinishJudge;
    }

    virtual QStringList triggerable(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer * &) const
    {
        JudgeStruct *judge = data.value<JudgeStruct *>();
        if (room->getCardPlace(judge->card->getEffectiveId()) == Player::PlaceJudge && TriggerSkill::triggerable(player))
            return QStringList(objectName());
        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        if (player->askForSkillInvoke(this, data)) {
            room->broadcastSkillInvoke(objectName(), player);
            return true;
        }
        return false;
    }

    virtual bool effect(TriggerEvent, Room *, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        JudgeStruct *judge = data.value<JudgeStruct *>();
        player->obtainCard(judge->card);
        return false;
    }
};

class Yiji : public MasochismSkill
{
public:
    Yiji() : MasochismSkill("yiji")
    {
        frequency = Frequent;
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *player, QVariant &data, ServerPlayer* &) const
    {
        if (TriggerSkill::triggerable(player)) {
            DamageStruct damage = data.value<DamageStruct>();
            QStringList trigger_list;
            for (int i = 1; i <= damage.damage; i++) {
                trigger_list << objectName();
            }

            return trigger_list;
        }

        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *guojia, QVariant &data, ServerPlayer *) const
    {
        if (guojia->askForSkillInvoke(this, data)) {
            room->broadcastSkillInvoke(objectName(), guojia);
            return true;
        }

        return false;
    }

    virtual void onDamaged(ServerPlayer *guojia, const DamageStruct &) const
    {
        Room *room = guojia->getRoom();

        QList<ServerPlayer *> _guojia;
        _guojia.append(guojia);
        QList<int> yiji_cards = room->getNCards(2, false);

        CardMoveReason preview_reason(CardMoveReason::S_REASON_PREVIEW, guojia->objectName(), objectName(), QString());

        CardsMoveStruct move(yiji_cards, NULL, guojia, Player::PlaceTable, Player::PlaceHand, preview_reason);
        QList<CardsMoveStruct> moves;
        moves.append(move);
        room->notifyMoveCards(true, moves, false, _guojia);
        room->notifyMoveCards(false, moves, false, _guojia);
        QList<int> origin_yiji = yiji_cards;
        while (room->askForYiji(guojia, yiji_cards, objectName(), true, false, true, -1, room->getAlivePlayers())) {
            CardsMoveStruct move(QList<int>(), guojia, NULL, Player::PlaceHand, Player::PlaceTable, preview_reason);
            foreach (int id, origin_yiji) {
                if (room->getCardPlace(id) != Player::DrawPile) {
                    move.card_ids << id;
                    yiji_cards.removeOne(id);
                }
            }
            origin_yiji = yiji_cards;
            QList<CardsMoveStruct> moves;
            moves.append(move);
            room->notifyMoveCards(true, moves, false, _guojia);
            room->notifyMoveCards(false, moves, false, _guojia);
            if (!guojia->isAlive())
                return;
        }

        if (!yiji_cards.isEmpty()) {
            CardsMoveStruct move(yiji_cards, guojia, NULL, Player::PlaceHand, Player::PlaceTable, preview_reason);
            QList<CardsMoveStruct> moves;
            moves.append(move);
            room->notifyMoveCards(true, moves, false, _guojia);
            room->notifyMoveCards(false, moves, false, _guojia);


            foreach (int id, yiji_cards) {
                guojia->obtainCard(Sanguosha->getCard(id), false);
            }
        }
    }
};

class Luoshen : public TriggerSkill
{
public:
    Luoshen() : TriggerSkill("luoshen")
    {
        events << EventPhaseStart;
        frequency = Frequent;
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *player, QVariant &, ServerPlayer * &) const
    {
        if (player->getPhase() == Player::Start) {
            if (TriggerSkill::triggerable(player))
                return QStringList(objectName());
        }
        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const
    {
        if (player->askForSkillInvoke(this)) {
            room->broadcastSkillInvoke(objectName(), player);
            return true;
        }
        return false;
    }

    virtual bool effect(TriggerEvent, Room *room, ServerPlayer *zhenji, QVariant &, ServerPlayer *) const
    {
        JudgeStruct judge;
        judge.pattern = ".|black";
        judge.good = true;
        judge.reason = objectName();
        judge.who = zhenji;

        QList<int> card_list;
        do {
            room->judge(judge);
            if (judge.isGood())
                card_list.append(judge.card->getEffectiveId());
            else
                break;
        } while (zhenji->askForSkillInvoke(this, QVariant(), false));

        QList<int> subcards;
        foreach(int id, card_list)
            if (room->getCardPlace(id) == Player::PlaceJudge && !subcards.contains(id))
                subcards << id;
        if (subcards.length() != 0) {
            DummyCard dummy(subcards);
            zhenji->obtainCard(&dummy);
        }

        return false;
    }
};

class Qingguo : public OneCardViewAsSkill
{
public:
    Qingguo() : OneCardViewAsSkill("qingguo")
    {
        filter_pattern = ".|black|.|hand";
        response_pattern = "jink";
        response_or_use = true;
    }

    virtual const Card *viewAs(const Card *originalCard) const
    {
        Jink *jink = new Jink(originalCard->getSuit(), originalCard->getNumber());
        jink->setSkillName(objectName());
        jink->addSubcard(originalCard->getId());
        jink->setShowSkill(objectName());
        return jink;
    }
};

ShensuCard::ShensuCard()
{
    mute = true;
}

bool ShensuCard::targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const
{
    Slash *slash = new Slash(NoSuit, 0);
    slash->setSkillName("shensu");
    slash->deleteLater();
    return slash->targetFilter(targets, to_select, Self);
}

void ShensuCard::use(Room *, ServerPlayer *source, QList<ServerPlayer *> &targets) const
{
    foreach (ServerPlayer *target, targets) {
        if (!source->canSlash(target, NULL, false))
            targets.removeOne(target);
    }

    if (targets.length() > 0) {
        QString index = "2";
        if (Sanguosha->currentRoomState()->getCurrentCardUsePattern().endsWith("1"))
            index = "1";

        QVariantList target_list;
        foreach (ServerPlayer *target, targets) {
            target_list << QVariant::fromValue(target);
        }

        source->tag["shensu_invoke" + index] = target_list;
        source->setFlags("shensu" + index);
    }
}

class ShensuViewAsSkill : public ViewAsSkill
{
public:
    ShensuViewAsSkill() : ViewAsSkill("shensu")
    {
    }

    virtual bool isEnabledAtPlay(const Player *) const
    {
        return false;
    }

    virtual bool isEnabledAtResponse(const Player *, const QString &pattern) const
    {
        return pattern.startsWith("@@shensu");
    }

    virtual bool viewFilter(const QList<const Card *> &selected, const Card *to_select) const
    {
        if (Sanguosha->currentRoomState()->getCurrentCardUsePattern().endsWith("1"))
            return false;
        else
            return selected.isEmpty() && to_select->isKindOf("EquipCard") && !Self->isJilei(to_select);
    }

    virtual const Card *viewAs(const QList<const Card *> &cards) const
    {
        if (Sanguosha->currentRoomState()->getCurrentCardUsePattern().endsWith("1")) {
            if (cards.isEmpty()) {
                ShensuCard *shensu = new ShensuCard;
                return shensu;
            }
        } else if (cards.length() == 1) {
            ShensuCard *card = new ShensuCard;
            card->addSubcards(cards);
            return card;
        }
        return NULL;
    }
};

class Shensu : public TriggerSkill
{
public:
    Shensu() : TriggerSkill("shensu")
    {
        events << EventPhaseChanging;
        view_as_skill = new ShensuViewAsSkill;
    }

    virtual bool canPreshow() const
    {
        return true;
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *xiahouyuan, QVariant &data, ServerPlayer * &) const
    {
        if (!TriggerSkill::triggerable(xiahouyuan))
            return QStringList();
        if (!Slash::IsAvailable(xiahouyuan))
            return QStringList();

        PhaseChangeStruct change = data.value<PhaseChangeStruct>();
        if (change.to == Player::Judge && !xiahouyuan->isSkipped(Player::Judge) && !xiahouyuan->isSkipped(Player::Draw)) {
            xiahouyuan->tag.remove("shensu_invoke1");
            return QStringList(objectName());
        } else if (change.to == Player::Play && xiahouyuan->canDiscard(xiahouyuan, "he") && !xiahouyuan->isSkipped(Player::Play)) {
            xiahouyuan->tag.remove("shensu_invoke2");
            return QStringList(objectName());
        }

        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *xiahouyuan, QVariant &data, ServerPlayer *) const
    {
        PhaseChangeStruct change = data.value<PhaseChangeStruct>();
        if (change.to == Player::Judge && room->askForUseCard(xiahouyuan, "@@shensu1", "@shensu1", 1)) {
            if (xiahouyuan->hasFlag("shensu1") && xiahouyuan->tag.contains("shensu_invoke1")) {
                xiahouyuan->skip(Player::Judge);
                xiahouyuan->skip(Player::Draw);
                return true;
            }
        } else if (change.to == Player::Play && room->askForUseCard(xiahouyuan, "@@shensu2", "@shensu2", 2, Card::MethodDiscard)) {
            if (xiahouyuan->hasFlag("shensu2") && xiahouyuan->tag.contains("shensu_invoke2")) {
                xiahouyuan->skip(Player::Play);
                return true;
            }
        }
        return false;
    }

    virtual bool effect(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        PhaseChangeStruct change = data.value<PhaseChangeStruct>();
        QVariantList target_list;
        if (change.to == Player::Judge) {
            target_list = player->tag["shensu_invoke1"].toList();
            player->tag.remove("shensu_invoke1");
        } else {
            target_list = player->tag["shensu_invoke2"].toList();
            player->tag.remove("shensu_invoke2");
        }

        Slash *slash = new Slash(Card::NoSuit, 0);
        slash->setSkillName("_shensu");
        QList<ServerPlayer *> targets;
        foreach (QVariant x, target_list) {
            targets << x.value<ServerPlayer *>();
        }

        room->useCard(CardUseStruct(slash, player, targets));
        return false;
    }

    virtual int getEffectIndex(const ServerPlayer *, const Card *card) const
    {
        return card->getSubcards().length() + 1;
    }
};

QiaobianAskCard::QiaobianAskCard()
{
    mute = true;
}

bool QiaobianAskCard::targetsFeasible(const QList<const Player *> &targets, const Player *Self) const
{
    Player::Phase phase = (Player::Phase)Self->getMark("qiaobianPhase");
    if (phase == Player::Draw)
        return targets.length() <= 2 && !targets.isEmpty();
    else if (phase == Player::Play)
        return targets.length() == 2;
    return false;
}

bool QiaobianAskCard::targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const
{
    Player::Phase phase = (Player::Phase)Self->getMark("qiaobianPhase");
    if (phase == Player::Draw)
        return targets.length() < 2 && to_select != Self && Self->canGetCard(to_select, "h");
    else if (phase == Player::Play) {
        if (targets.isEmpty())
            return (!to_select->getJudgingArea().isEmpty() || !to_select->getEquips().isEmpty());
        else if (targets.length() == 1){
            for (int i = 0; i < S_EQUIP_AREA_LENGTH; i++) {
                if (targets.first()->getEquip(i) && !to_select->getEquip(i))
                    return true;
            }
            foreach(const Card *card, targets.first()->getJudgingArea()){
                if (!Sanguosha->isProhibited(NULL, to_select, card) && !to_select->containsTrick(card->objectName()))
                    return true;
            }

        }
    }
    return false;
}

void QiaobianAskCard::onUse(Room *room, const CardUseStruct &card_use) const
{
    CardUseStruct use = card_use;
    ServerPlayer *zhanghe = use.from;
    Player::Phase phase = (Player::Phase)zhanghe->getMark("qiaobianPhase");
    if (phase == Player::Draw) {
        if (use.to.isEmpty())
            return;

        room->sortByActionOrder(use.to);
        foreach (ServerPlayer *p, use.to) {
            room->doAnimate(QSanProtocol::S_ANIMATE_INDICATE, zhanghe->objectName(), p->objectName());
        }
        foreach (ServerPlayer *target, use.to) {
            if (zhanghe->isAlive() && target->isAlive())
                room->cardEffect(this, zhanghe, target);
        }
    } else if (phase == Player::Play) {
        if (use.to.length() != 2)
            return;

        ServerPlayer *from = use.to.first();
        ServerPlayer *to = use.to.last();

        bool can_select = false;
        QList<int> disabled_ids;
        for (int i = 0; i < S_EQUIP_AREA_LENGTH; i++) {
            if (from->getEquip(i)){
                if (!to->getEquip(i))
                    can_select = true;
                else
                    disabled_ids << from->getEquip(i)->getEffectiveId();
            }
        }

        foreach(const Card *card, from->getJudgingArea()){
            if (!Sanguosha->isProhibited(NULL, to, card) && !to->containsTrick(card->objectName()))
                can_select = true;
            else
                disabled_ids << card->getEffectiveId();
        }

        if (can_select) {
            int card_id = room->askForCardChosen(zhanghe, from, "ej", "qiaobian", false, Card::MethodNone, disabled_ids);
            room->moveCardTo(Sanguosha->getCard(card_id), from, to, room->getCardPlace(card_id), CardMoveReason(CardMoveReason::S_REASON_TRANSFER, zhanghe->objectName(), "qiaobian", QString()));
        }
    }
}

void QiaobianAskCard::onEffect(const CardEffectStruct &effect) const
{
   Room *room = effect.from->getRoom();
    if (effect.from->canGetCard(effect.to, "h")) {
        int card_id = room->askForCardChosen(effect.from, effect.to, "h", "qiaobian", false, Card::MethodGet);
        CardMoveReason reason(CardMoveReason::S_REASON_EXTRACTION, effect.from->objectName());
        room->obtainCard(effect.from, Sanguosha->getCard(card_id), reason, false);
    }
}

class QiaobianAsk : public ZeroCardViewAsSkill
{
public:
    QiaobianAsk() : ZeroCardViewAsSkill("qiaobian_ask")
    {
        response_pattern = "@@qiaobian_ask";
    }

    virtual const Card *viewAs() const
    {
        return new QiaobianAskCard;
    }
};

class Qiaobian : public TriggerSkill
{
public:
    Qiaobian() : TriggerSkill("qiaobian")
    {
        events << EventPhaseChanging;
    }

    virtual bool canPreshow() const
    {
        return true;
    }

    virtual QStringList triggerable(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer * &) const
    {
        PhaseChangeStruct change = data.value<PhaseChangeStruct>();
        room->setPlayerMark(player, "qiaobianPhase", (int)change.to);
        int index = 0;
        switch (change.to) {
            case Player::RoundStart:
            case Player::Start:
            case Player::Finish:
            case Player::NotActive: return QStringList();

            case Player::Judge: index = 1; break;
            case Player::Draw: index = 2; break;
            case Player::Play: index = 3; break;
            case Player::Discard: index = 4; break;
            case Player::PhaseNone: Q_ASSERT(false);
        }
        if (TriggerSkill::triggerable(player) && index > 0 && player->canDiscard(player, "h") && !player->isSkipped(change.to))
            return QStringList(objectName());
        return QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *zhanghe, QVariant &data, ServerPlayer *) const
    {
        PhaseChangeStruct change = data.value<PhaseChangeStruct>();
        static QStringList phase_strings;
        if (phase_strings.isEmpty())
            phase_strings << "round_start" << "start" << "judge" << "draw"
            << "play" << "discard" << "finish" << "not_active";
        int index = static_cast<int>(change.to);

        QString discard_prompt = QString("#qiaobian:::%1").arg(phase_strings[index]);

        if (room->askForDiscard(zhanghe, objectName(), 1, 1, true, false, discard_prompt, true)) {
            room->broadcastSkillInvoke("qiaobian", zhanghe);
            return true;
        }
        return false;
    }

    virtual bool effect(TriggerEvent, Room *room, ServerPlayer *zhanghe, QVariant &data, ServerPlayer *) const
    {
        PhaseChangeStruct change = data.value<PhaseChangeStruct>();
        zhanghe->skip(change.to);
        int index = 0;
        switch (change.to) {
            case Player::RoundStart:
            case Player::Start:
            case Player::Finish:
            case Player::NotActive: return false;

            case Player::Judge: index = 1; break;
            case Player::Draw: index = 2; break;
            case Player::Play: index = 3; break;
            case Player::Discard: index = 4; break;
            case Player::PhaseNone: Q_ASSERT(false);
        }
        if (index == 2 || index == 3) {
            QString use_prompt = QString("@qiaobian-%1").arg(index);
            room->askForUseCard(zhanghe, "@@qiaobian_ask", use_prompt, index);
        }
        return false;
    }
};

class Duanliang : public OneCardViewAsSkill
{
public:
    Duanliang() : OneCardViewAsSkill("duanliang")
    {
        filter_pattern = "BasicCard,EquipCard|black";
        response_or_use = true;
    }

    virtual const Card *viewAs(const Card *originalCard) const
    {
        SupplyShortage *shortage = new SupplyShortage(originalCard->getSuit(), originalCard->getNumber());
        shortage->setSkillName(objectName());
        shortage->setShowSkill(objectName());
        shortage->addSubcard(originalCard);

        return shortage;
    }
};

class DuanliangTargetMod : public TargetModSkill
{
public:
    DuanliangTargetMod() : TargetModSkill("#duanliang-target")
    {
        pattern = "SupplyShortage";
    }

    virtual int getDistanceLimit(const Player *from, const Card *card) const
    {
        if (!Sanguosha->matchExpPattern(pattern, from, card))
            return 0;

        if (from->hasShownSkill("duanliang"))
            return 1;
        else
            return 0;
    }
};

class Jushou : public PhaseChangeSkill
{
public:
    Jushou() : PhaseChangeSkill("jushou")
    {
        frequency = Frequent;
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *player, QVariant &, ServerPlayer * &) const
    {
        return (PhaseChangeSkill::triggerable(player) && player->getPhase() == Player::Finish) ? QStringList(objectName()) : QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        if (player->askForSkillInvoke(this, data)) {
            room->broadcastSkillInvoke(objectName(), player);
            return true;
        }
        return false;
    }

    virtual bool onPhaseChange(ServerPlayer *caoren) const
    {
        caoren->drawCards(3, objectName());
        caoren->turnOver();
        return false;
    }
};

QiangxiCard::QiangxiCard()
{
}

bool QiangxiCard::targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const
{
    if (!targets.isEmpty() || to_select == Self)
        return false;

    int rangefix = 0;
    if (!subcards.isEmpty() && Self->getWeapon() && Self->getWeapon()->getId() == subcards.first()) {
        const Weapon *card = qobject_cast<const Weapon *>(Self->getWeapon()->getRealCard());
        rangefix += card->getRange() - 1;
    }
    int distance = Self->distanceTo(to_select, rangefix);
    if (distance == -1)
        return false;
    return distance <= Self->getAttackRange();
}

void QiangxiCard::extraCost(Room *room, const CardUseStruct &card_use) const
{
    if (card_use.card->getSubcards().isEmpty())
        room->loseHp(card_use.from);

    SkillCard::extraCost(room, card_use);
}

void QiangxiCard::onEffect(const CardEffectStruct &effect) const
{
    effect.to->getRoom()->damage(DamageStruct("qiangxi", effect.from, effect.to));
}

class Qiangxi : public ViewAsSkill
{
public:
    Qiangxi() : ViewAsSkill("qiangxi")
    {
    }

    virtual bool isEnabledAtPlay(const Player *player) const
    {
        return !player->hasUsed("QiangxiCard");
    }

    virtual bool viewFilter(const QList<const Card *> &selected, const Card *to_select) const
    {
        return selected.isEmpty() && to_select->isKindOf("Weapon") && !Self->isJilei(to_select);
    }

    virtual const Card *viewAs(const QList<const Card *> &cards) const
    {
        if (cards.isEmpty()) {
            QiangxiCard *card = new QiangxiCard;
            card->setShowSkill(objectName());
            return card;
        } else if (cards.length() == 1) {
            QiangxiCard *card = new QiangxiCard;
            card->addSubcards(cards);
            card->setShowSkill(objectName());
            return card;
        } else
            return NULL;
    }

    virtual int getEffectIndex(const ServerPlayer *, const Card *card) const
    {
        return 2 - card->subcardsLength();
    }
};

QuhuCard::QuhuCard()
{
}

bool QuhuCard::targetFilter(const QList<const Player *> &targets, const Player *to_select, const Player *Self) const
{
    return targets.isEmpty() && to_select->getHp() > Self->getHp() && !to_select->isKongcheng();
}

void QuhuCard::extraCost(Room *, const CardUseStruct &card_use) const
{
    ServerPlayer *xunyu = card_use.from;
    PindianStruct *pd = xunyu->pindianSelect(card_use.to.first(), "quhu");
    xunyu->tag["quhu_pd"] = QVariant::fromValue(pd);
}

void QuhuCard::onEffect(const CardEffectStruct &effect) const
{
    PindianStruct *pd = effect.from->tag["quhu_pd"].value<PindianStruct *>();
    effect.from->tag.remove("quhu_pd");
    if (pd != NULL) {
        bool success = effect.from->pindian(pd);
        pd = NULL;

        Room *room = effect.to->getRoom();
        if (success) {
            QList<ServerPlayer *> players = room->getOtherPlayers(effect.to), wolves;
            foreach (ServerPlayer *player, players) {
                if (effect.to->inMyAttackRange(player))
                    wolves << player;
            }

            if (wolves.isEmpty()) {
                LogMessage log;
                log.type = "#QuhuNoWolf";
                log.from = effect.from;
                log.to << effect.to;
                room->sendLog(log);

                return;
            }

            ServerPlayer *wolf = room->askForPlayerChosen(effect.from, wolves, "quhu", QString("@quhu-damage:%1").arg(effect.to->objectName()));

            room->doAnimate(QSanProtocol::S_ANIMATE_INDICATE, effect.to->objectName(), wolf->objectName());
            room->damage(DamageStruct("quhu", effect.to, wolf));
        } else {
            room->doAnimate(QSanProtocol::S_ANIMATE_INDICATE, effect.to->objectName(), effect.from->objectName());
            room->damage(DamageStruct("quhu", effect.to, effect.from));
        }
    } else
        Q_ASSERT(false);
}

class Quhu : public ZeroCardViewAsSkill
{
public:
    Quhu() : ZeroCardViewAsSkill("quhu")
    {
    }

    virtual bool isEnabledAtPlay(const Player *player) const
    {
        return !player->hasUsed("QuhuCard") && !player->isKongcheng();
    }

    virtual const Card *viewAs() const
    {
        QuhuCard *card = new QuhuCard;
        card->setShowSkill(objectName());
        return card;
    }
};

class Jieming : public MasochismSkill
{
public:
    Jieming() : MasochismSkill("jieming")
    {

    }

    virtual QStringList triggerable(TriggerEvent triggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer * &ask_who) const
    {
        if (TriggerSkill::triggerable(triggerEvent, room, player, data, ask_who).contains(objectName())) {
            DamageStruct damage = data.value<DamageStruct>();
            QStringList trigger_list;
            for (int i = 1; i <= damage.damage; i++) {
                trigger_list << objectName();
            }

            return trigger_list;
        }

        return QStringList();
    }


    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const
    {
        if (!player->isAlive())
            return false;

        ServerPlayer *target = room->askForPlayerChosen(player, room->getAlivePlayers(), objectName(), "jieming-invoke", true, true);
        if (target != NULL) {
            room->broadcastSkillInvoke(objectName(), (target == player ? 2 : 1), player);

            QStringList target_list = player->tag["jieming_target"].toStringList();
            target_list.append(target->objectName());
            player->tag["jieming_target"] = target_list;

            return true;
        }
        return false;
    }

    virtual void onDamaged(ServerPlayer *xunyu, const DamageStruct &) const
    {
        QStringList target_list = xunyu->tag["jieming_target"].toStringList();
        QString target_name = target_list.last();
        target_list.removeLast();
        xunyu->tag["jieming_target"] = target_list;

        ServerPlayer *to = NULL;

        foreach (ServerPlayer *p, xunyu->getRoom()->getPlayers()) {
            if (p->objectName() == target_name) {
                to = p;
                break;
            }
        }

        if (to != NULL) {
            int upper = qMin(5, to->getMaxHp());
            int x = upper - to->getHandcardNum();
            if (x > 0)
                to->drawCards(x);
        }
    }
};

class Xingshang : public TriggerSkill
{
public:
    Xingshang() : TriggerSkill("xingshang")
    {
        events << Death;
        frequency = Frequent;
    }

    virtual QStringList triggerable(TriggerEvent, Room *, ServerPlayer *player, QVariant &data, ServerPlayer * &) const
    {
        DeathStruct death = data.value<DeathStruct>();
        ServerPlayer *dead = death.who;
        if (dead->isNude() || player == dead)
            return QStringList();
        return (TriggerSkill::triggerable(player) && player->isAlive()) ? QStringList(objectName()) : QStringList();
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &data, ServerPlayer *) const
    {
        if (player->askForSkillInvoke(this, data)) {
            room->broadcastSkillInvoke(objectName(), player);
            return true;
        }
        return false;
    }

    virtual bool effect(TriggerEvent, Room *room, ServerPlayer *caopi, QVariant &data, ServerPlayer *) const
    {
        DeathStruct death = data.value<DeathStruct>();
        ServerPlayer *player = death.who;
        if (player->isNude() || caopi == player)
            return false;
        DummyCard dummy(player->handCards());
        dummy.addSubcards(player->getEquips());
        if (dummy.subcardsLength() > 0) {
            CardMoveReason reason(CardMoveReason::S_REASON_RECYCLE, caopi->objectName());
            room->obtainCard(caopi, &dummy, reason, false);
        }
        return false;
    }
};

class Fangzhu : public MasochismSkill
{
public:
    Fangzhu() : MasochismSkill("fangzhu")
    {
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const
    {
        ServerPlayer *to = room->askForPlayerChosen(player, room->getOtherPlayers(player), objectName(), "fangzhu-invoke", true, true);
        if (to != NULL) {
            room->broadcastSkillInvoke(objectName(), (to->faceUp() ? 1 : 2), player);
            //player->tag["fangzhu_invoke"] = QVariant::fromValue(to);
            QStringList target_list = player->tag["fangzhu_target"].toStringList();
            target_list.append(to->objectName());
            player->tag["fangzhu_target"] = target_list;
            return true;
        }
        return false;
    }

    virtual void onDamaged(ServerPlayer *caopi, const DamageStruct &) const
    {
        //ServerPlayer *to = caopi->tag["fangzhu_invoke"].value<ServerPlayer *>();
        QStringList target_list = caopi->tag["fangzhu_target"].toStringList();
        QString target_name = target_list.last();
        target_list.removeLast();
        caopi->tag["fangzhu_target"] = target_list;
        ServerPlayer *to = NULL;
        foreach (ServerPlayer *p, caopi->getRoom()->getAllPlayers()) {
            if (p->objectName() == target_name) {
                to = p;
                break;
            }
        }

        if (to) {
            if (caopi->isWounded())
                to->drawCards(caopi->getLostHp(), objectName());
            to->turnOver();
        }
    }
};

class Xiaoguo : public TriggerSkill
{
public:
    Xiaoguo() : TriggerSkill("xiaoguo")
    {
        events << EventPhaseStart;
    }

    virtual TriggerList triggerable(TriggerEvent, Room *room, ServerPlayer *player, QVariant &) const
    {
        TriggerList skill_list;
        if (player != NULL && player->getPhase() == Player::Finish) {
            QList<ServerPlayer *> yuejins = room->findPlayersBySkillName(objectName());
            foreach (ServerPlayer *yuejin, yuejins) {
                if (yuejin != NULL && player != yuejin && yuejin->canDiscard(yuejin, "h"))
                    skill_list.insert(yuejin, QStringList(objectName()));
            }
        }
        return skill_list;
    }

    virtual bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *ask_who) const
    {
        if (room->askForCard(ask_who, ".Basic", "@xiaoguo", QVariant(), objectName())) {
            room->doAnimate(QSanProtocol::S_ANIMATE_INDICATE, ask_who->objectName(), player->objectName());
            room->broadcastSkillInvoke(objectName(), 1, ask_who);
            return true;
        }
        return false;
    }
    virtual bool effect(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *ask_who) const
    {
        if (!room->askForCard(player, ".Equip", "@xiaoguo-discard", QVariant())) {
            room->broadcastSkillInvoke(objectName(), 2, ask_who);
            room->damage(DamageStruct("xiaoguo", ask_who, player));
        } else {
            room->broadcastSkillInvoke(objectName(), 3, ask_who);
        }
        return false;
    }
};

HuibianCard::HuibianCard()
{
    setSkillName("huibian");
}

bool HuibianCard::targetFilter(const QList<const Player *> &targets, const Player *target, const Player *) const
{
    return targets.length() < 2 && target->hasShownOneGeneral() && target->getKingdom() == "wei"
        && target->getRole() != "careerist" && (targets.isEmpty() || (target != targets.first() && target->isWounded()));
}

bool HuibianCard::targetsFeasible(const QList<const Player *> &targets, const Player *) const
{
    return targets.length() == 2;
}

const Card *HuibianCard::validate(CardUseStruct &use) const
{
    if (!use.from->hasSkill("huibian") || use.from->getPhase() != Player::Play
        || use.from->hasUsed("HuibianCard") || use.to.length() != 2 || !getSubcards().isEmpty()
        || !targetFilter({}, use.to.first(), use.from)
        || !targetFilter({use.to.first()}, use.to.last(), use.from))
        return NULL;
    return this;
}

void HuibianCard::onUse(Room *room, const CardUseStruct &use) const
{
    CardUseStruct ordered = use;
    HuibianCard *card = new HuibianCard;
    card->deleteLater();
    card->setShowSkill("huibian");
    card->damage_target = use.to.first()->objectName();
    ordered.card = card;
    card->SkillCard::onUse(room, ordered);
}

void HuibianCard::use(Room *room, ServerPlayer *source, QList<ServerPlayer *> &targets) const
{
    if (targets.length() != 2) return;
    ServerPlayer *damaged = targets.first()->objectName() == damage_target ? targets.first() : targets.last();
    ServerPlayer *healed = targets.first() == damaged ? targets.last() : targets.first();
    if (damaged->isAlive()) {
        room->damage(DamageStruct("huibian", source, damaged));
        if (damaged->isAlive()) damaged->drawCards(2, "huibian");
    }
    if (healed->isAlive()) {
        RecoverStruct recover;
        recover.who = source;
        room->recover(healed, recover);
    }
}

class Huibian : public ZeroCardViewAsSkill
{
public:
    Huibian() : ZeroCardViewAsSkill("huibian") {}
    bool isEnabledAtPlay(const Player *player) const override { return !player->hasUsed("HuibianCard"); }
    const Card *viewAs() const override
    {
        HuibianCard *card = new HuibianCard;
        card->setShowSkill(objectName());
        return card;
    }
};

class Jieyue : public TriggerSkill
{
public:
    Jieyue() : TriggerSkill("jieyue")
    {
        events << EventPhaseStart;
    }

    QStringList triggerable(TriggerEvent, Room *, ServerPlayer *player, QVariant &, ServerPlayer *&) const override
    {
        if (TriggerSkill::triggerable(player) && player->getPhase() == Player::Start && !player->isKongcheng())
            return QStringList(objectName());
        return {};
    }

    bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const override
    {
        QList<ServerPlayer *> targets;
        foreach (ServerPlayer *other, room->getOtherPlayers(player)) {
            if (!other->hasShownOneGeneral() || other->getKingdom() != "wei" || other->getRole() == "careerist")
                targets << other;
        }
        if (targets.isEmpty()) return false;
        ServerPlayer *target = room->askForPlayerChosen(player, targets, objectName(), "@jieyue-target", true);
        if (!target) return false;
        const QList<int> ids = room->askForExchange(player, objectName(), 1, 1, "@jieyue-give:" + target->objectName(), QString(), ".|.|.|hand");
        if (ids.isEmpty() || room->getCardOwner(ids.first()) != player || room->getCardPlace(ids.first()) != Player::PlaceHand)
            return false;
        QVariantList details;
        details << QVariant::fromValue(target) << ids.first();
        player->tag["JieyueGift"] = details;
        return true;
    }

    bool effect(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const override
    {
        const QVariantList details = player->tag.take("JieyueGift").toList();
        ServerPlayer *target = details.value(0).value<ServerPlayer *>();
        int id = details.value(1).toInt();
        if (!target || target->isDead() || room->getCardOwner(id) != player || room->getCardPlace(id) != Player::PlaceHand)
            return false;
        room->obtainCard(target, Sanguosha->getCard(id), CardMoveReason(CardMoveReason::S_REASON_GIVE, player->objectName(), target->objectName(), objectName(), QString()), false);
        if (target->isDead() || player->isDead()) return false;

        QStringList commands{"command1", "command2", "command3", "command4", "command5", "command6"};
        qShuffle(commands);
        commands = commands.mid(0, 2);
        const QString command = room->askForChoice(player, "command", commands.join("+"), QVariant(),
            "@startcommand:" + target->objectName() + ":jieyue:#" + commands.first() + ":#" + commands.last());
        ServerPlayer *damage_target = NULL;
        if (command == "command1")
            damage_target = room->askForPlayerChosen(player, room->getAlivePlayers(), objectName(), "@command-damage");

        if (room->askForChoice(target, "jieyue_command", "yes+no", QVariant::fromValue(player),
            "@jieyue-command:" + player->objectName() + "::#" + command) != "yes") {
            room->addPlayerMark(player, "JieyueExtraDraw", 3);
            return false;
        }

        if (command == "command1" && damage_target) {
            room->damage(DamageStruct(objectName(), target, damage_target));
        } else if (command == "command2") {
            target->drawCards(1, objectName());
            if (target->isAlive() && player->isAlive()) {
                int count = qMin(2, target->getCardCount(true));
                if (count > 0) {
                    DummyCard give(room->askForExchange(target, objectName(), count, count, "@command-give:" + player->objectName()));
                    if (give.subcardsLength() > 0)
                        room->obtainCard(player, &give, CardMoveReason(CardMoveReason::S_REASON_GIVE, target->objectName(), player->objectName(), objectName(), QString()), false);
                }
            }
        } else if (command == "command3") {
            room->loseHp(target);
        } else if (command == "command4") {
            room->setPlayerCardLimitation(target, "use,response", ".|.|.|hand", false);
            room->setPlayerMark(target, "JieyueCommand4", 1);
        } else if (command == "command5") {
            target->turnOver();
            room->setPlayerMark(target, "JieyueCommand5", 1);
        } else if (command == "command6") {
            QList<int> keep;
            if (!target->isKongcheng()) keep << room->askForCardChosen(target, target, "h", objectName());
            if (target->hasEquip()) keep << room->askForCardChosen(target, target, "e", objectName());
            DummyCard discard;
            foreach (const Card *card, target->getCards("he")) {
                if (!keep.contains(card->getId()) && target->canDiscard(target, card->getId()))
                    discard.addSubcard(card);
            }
            if (discard.subcardsLength() > 0) room->throwCard(&discard, target);
        }
        if (player->isAlive()) player->drawCards(1, objectName());
        return false;
    }
};

class JieyueCommandRule : public TriggerSkill
{
public:
    JieyueCommandRule() : TriggerSkill("#jieyue-command")
    {
        global = true;
        events << DrawNCards << PreHpRecover << EventPhaseChanging;
    }

    void record(TriggerEvent event, Room *room, ServerPlayer *player, QVariant &data) const override
    {
        if (!player) return;
        if (event == DrawNCards && player->getMark("JieyueExtraDraw") > 0) {
            data = data.toInt() + player->getMark("JieyueExtraDraw");
            room->setPlayerMark(player, "JieyueExtraDraw", 0);
        }
        if (event == EventPhaseChanging && data.value<PhaseChangeStruct>().to == Player::NotActive) {
            room->setPlayerMark(player, "JieyueExtraDraw", 0);
            foreach (ServerPlayer *target, room->getAllPlayers(true)) {
                if (target->getMark("JieyueCommand4") > 0) {
                    room->setPlayerMark(target, "JieyueCommand4", 0);
                    room->removePlayerCardLimitation(target, "use,response", ".|.|.|hand$0");
                }
                if (target->getMark("JieyueCommand5") > 0)
                    room->setPlayerMark(target, "JieyueCommand5", 0);
            }
        }
    }

    QStringList triggerable(TriggerEvent event, Room *, ServerPlayer *player, QVariant &, ServerPlayer *&) const override
    {
        return event == PreHpRecover && player && player->getMark("JieyueCommand5") > 0 ? QStringList(objectName()) : QStringList();
    }

    bool effect(TriggerEvent, Room *, ServerPlayer *, QVariant &, ServerPlayer *) const override { return true; }
};

class Jianan : public TriggerSkill
{
public:
    Jianan() : TriggerSkill("jianan$")
    {
        frequency = Compulsory;
    }
};

class EliteGeneralFlag : public TriggerSkill
{
public:
    EliteGeneralFlag() : TriggerSkill("elitegeneralflag")
    {
        events << EventPhaseStart << TurnStart << Death << EventLoseSkill;
        global = true;
    }

    void record(TriggerEvent event, Room *room, ServerPlayer *player, QVariant &data) const override
    {
        if (!player || (event != TurnStart && event != Death
            && (event != EventLoseSkill || data.toString().section(':', 0, 0) != "jianan")))
            return;
        foreach (ServerPlayer *target, room->getAllPlayers(true)) {
            const QStringList grant = target->tag.value("JiananGrant").toStringList();
            if (grant.length() != 2 || (grant.first() != player->objectName() && (event != Death || target != player))) continue;
            target->tag.remove("JiananGrant");
            room->removePlayerDisableShow(target, objectName());
            room->handleAcquireDetachSkills(target, "-" + grant.last(), true);
        }
    }

    QStringList triggerable(TriggerEvent event, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *&) const override
    {
        if (event != EventPhaseStart || !player || player->getPhase() != Player::Start
            || player->getKingdom() != "wei" || player->getRole() == "careerist" || !player->hasShownOneGeneral()
            || !player->canDiscard(player, "he") || positions(player).isEmpty() || available(room).isEmpty())
            return {};
        ServerPlayer *lord = room->getLord("wei");
        return lord && lord->hasLordSkill("jianan") && lord->hasShownSkill("jianan") ? QStringList(objectName()) : QStringList();
    }

    bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const override
    {
        return room->askForCard(player, "..", "@elitegeneralflag", QVariant(), objectName()) != NULL;
    }

    bool effect(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *) const override
    {
        ServerPlayer *lord = room->getLord("wei");
        const QStringList places = positions(player);
        if (!lord || !lord->hasLordSkill("jianan") || player->isDead() || places.isEmpty()) return false;
        const QString place = places.length() == 1 ? places.first()
            : room->askForChoice(player, "jianan_hide", places.join("+"));
        const bool head = place == "head";
        if (head ? player->hasShownGeneral1() : player->hasShownGeneral2())
            player->hideGeneral(head);
        if (player->isDead() || lord->isDead()) return false;
        const QStringList choices = available(room);
        if (choices.isEmpty()) return false;
        const QString skill = room->askForChoice(player, "jianan_skill", choices.join("+"), QVariant(), "@jianan-skill");
        player->tag["JiananGrant"] = QStringList{lord->objectName(), skill};
        room->setPlayerDisableShow(player, head ? "h" : "d", objectName());
        room->acquireSkill(player, skill);
        return false;
    }

private:
    static QStringList positions(const ServerPlayer *player)
    {
        const General *head = player->getActualGeneral1(), *deputy = player->getActualGeneral2();
        const bool both = player->hasShownAllGenerals();
        QStringList choices;
        if (head && !head->isLord() && !head->objectName().startsWith("sujiang") && (both || !player->hasShownGeneral1()))
            choices << "head";
        if (deputy && !deputy->isLord() && !deputy->objectName().startsWith("sujiang") && (both || !player->hasShownGeneral2()))
            choices << "deputy";
        return choices;
    }

    static QStringList available(Room *room)
    {
        QStringList choices{"tuxi", "qiaobian", "xiaoguo", "jieyue", "duanliang"};
        foreach (const ServerPlayer *player, room->getAlivePlayers()) {
            foreach (const QString &skill, QStringList(choices)) {
                if (player->hasSkill(skill, true) || (player->getActualGeneral1() && player->getActualGeneral1()->hasSkill(skill))
                    || (player->getActualGeneral2() && player->getActualGeneral2()->hasSkill(skill)))
                    choices.removeOne(skill);
            }
        }
        return choices;
    }
};

class Zongyu : public TriggerSkill
{
public:
    Zongyu() : TriggerSkill("zongyu")
    {
        events << CardsMoveOneTime << CardFinished;
    }

    TriggerList triggerable(TriggerEvent event, Room *room, ServerPlayer *player, QVariant &data) const override
    {
        TriggerList result;
        const Card *used = event == CardFinished ? data.value<CardUseStruct>().card : NULL;
        if (used && TriggerSkill::triggerable(player)
            && used->isKindOf("Horse") && availableSixDragons(room, player) >= 0)
            result.insert(player, QStringList(objectName()));
        if (event == CardsMoveOneTime) {
            const CardsMoveOneTimeStruct move = data.value<CardsMoveOneTimeStruct>();
            if (move.to != player || !player || !player->isAlive() || move.to_place != Player::PlaceEquip || move.reason.m_skillName == objectName())
                return result;
            const Card *horse = player->getDefensiveHorse();
            if (!horse || !horse->isKindOf("SixDragons") || !move.card_ids.contains(horse->getId())) return result;
            foreach (ServerPlayer *owner, room->findPlayersBySkillName(objectName())) {
                if (owner != player && (owner->getDefensiveHorse() || owner->getOffensiveHorse()))
                    result.insert(owner, QStringList(objectName()));
            }
        }
        return result;
    }

    bool cost(TriggerEvent, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *owner) const override
    {
        return owner->askForSkillInvoke(this, QVariant::fromValue(player));
    }

    bool effect(TriggerEvent event, Room *room, ServerPlayer *player, QVariant &, ServerPlayer *owner) const override
    {
        if (event == CardFinished) {
            const int id = availableSixDragons(room, owner);
            if (id >= 0) {
                QList<CardsMoveStruct> moves;
                const QList<const Card *> horses{owner->getOffensiveHorse(), owner->getDefensiveHorse()};
                foreach (const Card *horse, horses) {
                    if (horse) moves << CardsMoveStruct(horse->getId(), NULL, Player::DiscardPile,
                        CardMoveReason(CardMoveReason::S_REASON_CHANGE_EQUIP, owner->objectName(), objectName(), QString()));
                }
                moves << CardsMoveStruct(id, owner, Player::PlaceEquip,
                    CardMoveReason(CardMoveReason::S_REASON_PUT, owner->objectName(), objectName(), QString()));
                room->moveCardsAtomic(moves, true);
            }
        } else {
            if (owner->isDead() || player->isDead() || !player->getDefensiveHorse()
                || !player->getDefensiveHorse()->isKindOf("SixDragons"))
                return false;
            QList<CardsMoveStruct> moves;
            QList<ServerPlayer *> players{owner, player};
            for (int i = 0; i < players.length(); ++i) {
                ServerPlayer *from = players.at(i), *to = players.at(1 - i);
                const QList<const Card *> horses{from->getOffensiveHorse(), from->getDefensiveHorse()};
                foreach (const Card *horse, horses) {
                    if (horse) moves << CardsMoveStruct(horse->getId(), to, Player::PlaceEquip,
                        CardMoveReason(CardMoveReason::S_REASON_SWAP, from->objectName(), to->objectName(), objectName(), QString()));
                }
            }
            LogMessage log;
            log.type = "#ZongyuSwap";
            log.from = owner;
            log.to << player;
            room->sendLog(log);
            room->moveCardsAtomic(moves, true);
        }
        return false;
    }

private:
    static int availableSixDragons(Room *room, ServerPlayer *owner)
    {
        foreach (ServerPlayer *other, room->getOtherPlayers(owner)) {
            const Card *horse = other->getDefensiveHorse();
            if (horse && horse->isKindOf("SixDragons")) return horse->getId();
        }
        foreach (int id, room->getDiscardPile()) {
            if (Sanguosha->getEngineCard(id)->isKindOf("SixDragons")) return id;
        }
        return -1;
    }
};

void StandardPackage::addWeiGenerals()
{
    General *caocao = new General(this, "caocao", "wei"); // WEI 001
    caocao->addCompanion("dianwei");
    caocao->addCompanion("xuchu");
    caocao->addSkill(new Jianxiong);

    General *lord_caocao = new General(this, "lord_caocao$", "wei", 4, true, true);
    lord_caocao->addSkill(new Jianan);
    lord_caocao->addSkill(new Huibian);
    lord_caocao->addSkill(new Zongyu);
    skills << new EliteGeneralFlag << new Jieyue << new JieyueCommandRule;
    insertRelatedSkills("jianan", "elitegeneralflag");
    addMetaObject<HuibianCard>();

    General *simayi = new General(this, "simayi", "wei", 3); // WEI 002
    simayi->addSkill(new Fankui);
    simayi->addSkill(new Guicai);

    General *xiahoudun = new General(this, "xiahoudun", "wei"); // WEI 003
    xiahoudun->addCompanion("xiahouyuan");
    xiahoudun->addSkill(new Ganglie);

    General *zhangliao = new General(this, "zhangliao", "wei"); // WEI 004
    zhangliao->addSkill(new Tuxi);

    General *xuchu = new General(this, "xuchu", "wei"); // WEI 005
    xuchu->addSkill(new Luoyi);
    xuchu->addSkill(new LuoyiDamage);
    insertRelatedSkills("luoyi", "#luoyi-damage");

    General *guojia = new General(this, "guojia", "wei", 3); // WEI 006
    guojia->addSkill(new Tiandu);
    guojia->addSkill(new Yiji);

    General *zhenji = new General(this, "zhenji", "wei", 3, false); // WEI 007
    zhenji->addSkill(new Qingguo);
    zhenji->addSkill(new Luoshen);

    General *xiahouyuan = new General(this, "xiahouyuan", "wei"); // WEI 008
    xiahouyuan->addSkill(new Shensu);
    xiahouyuan->addSkill(new SlashNoDistanceLimitSkill("shensu"));
    insertRelatedSkills("shensu", "#shensu-slash-ndl");

    General *zhanghe = new General(this, "zhanghe", "wei"); // WEI 009
    zhanghe->addSkill(new Qiaobian);

    General *xuhuang = new General(this, "xuhuang", "wei"); // WEI 010
    xuhuang->addSkill(new Duanliang);
    xuhuang->addSkill(new DuanliangTargetMod);
    insertRelatedSkills("duanliang", "#duanliang-target");

    General *caoren = new General(this, "caoren", "wei"); // WEI 011
    caoren->addSkill(new Jushou);

    General *dianwei = new General(this, "dianwei", "wei"); // WEI 012
    dianwei->addSkill(new Qiangxi);

    General *xunyu = new General(this, "xunyu", "wei", 3); // WEI 013
    xunyu->addSkill(new Quhu);
    xunyu->addSkill(new Jieming);

    General *caopi = new General(this, "caopi", "wei", 3); // WEI 014
    caopi->addCompanion("zhenji");
    caopi->addSkill(new Xingshang);
    caopi->addSkill(new Fangzhu);

    General *yuejin = new General(this, "yuejin", "wei", 4); // WEI 016
    yuejin->addSkill(new Xiaoguo);

    //    addMetaObject<TuxiCard>();
    addMetaObject<ShensuCard>();
    addMetaObject<QiaobianAskCard>();
    addMetaObject<QiangxiCard>();
    addMetaObject<QuhuCard>();

    skills << new QiaobianAsk;
}
