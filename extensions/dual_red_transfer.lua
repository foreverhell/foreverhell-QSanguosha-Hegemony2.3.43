local extension = sgs.Package("dual_red_transfer")
local general = sgs.General(extension, "dual_red_transfer_general", "wei", 4, true)
general:setSecondKingdom("shu")

local filter = sgs.CreateFilterSkill{
    name = "dual_red_transfer_filter",
    view_filter = function(self, card, player)
        return player and player:hasShownSkill("dual_red_transfer_skill")
            and card:isRed() and not card:isTransferable()
            and player:getRoom():getCardPlace(card:getEffectiveId()) == sgs.Player_PlaceHand
    end,
    view_as = function(self, card, player)
        local wrapped = sgs.Sanguosha:getWrappedCard(card:getEffectiveId())
        wrapped:setTransferable(true)
        wrapped:setModified(true)
        return wrapped
    end,
}

local skill = sgs.CreateTriggerSkill{
    name = "dual_red_transfer_skill",
    frequency = sgs.Skill_Compulsory,
    can_preshow = false,
    view_as_skill = filter,
}

general:addSkill(skill)

sgs.LoadTranslationTable{
    ["dual_red_transfer"] = "双势力示例",
    ["dual_red_transfer_general"] = "魏蜀使",
    ["dual_red_transfer_skill"] = "赤盟",
    [":dual_red_transfer_skill"] = "锁定技，你的红色手牌视为具有“合纵”标识。",
}

return extension
