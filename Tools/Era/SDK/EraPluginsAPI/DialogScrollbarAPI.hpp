#pragma once

// Include after the owning plugin's H3API header. No hooks or wheel forwarding.
namespace era_dialog
{
inline void SetScrollbarInteraction(h3::H3DlgScrollbar *bar, bool enabled)
{
    // The native drag loop owns the pressed control until mouse-up.
    if (!bar || bar->IsSet(h3::eControlState::PRESSED)) return;
    enabled = enabled && bar->IsVisible();
    // HD_WOG checks VISIBLE/SHADED and ignores ACTIVE when processing the wheel.
    bar->SetShaded(!enabled);
    if (enabled) bar->Activate(); else bar->DeActivate();
}

// Coordinates are local to the dialog; enabled also carries permanent locks.
inline void UpdateScrollbarPanel(h3::H3DlgScrollbar *bar, h3::H3BaseDlg *owner,
    int x, int y, int width, int height, bool enabled = true, const h3::H3Msg *message = nullptr)
{
    if (!bar || !owner) return;
    const auto mouse = message && (message->IsMouseOver() || message->command == h3::eMsgCommand::MOUSE_WHEEL)
        ? h3::H3POINT{message->GetX(),message->GetY()} : h3::H3POINT::GetCursorPosition();
    const int mx = mouse.x - owner->GetX(), my = mouse.y - owner->GetY();
    const bool shaded=bar->IsSet(h3::eControlState::SHADED);
    SetScrollbarInteraction(bar, enabled && P_WindowManager->lastDlg == owner &&
        mx >= x && mx < x + width && my >= y && my < y + height);
    if(bar->IsVisible() && P_WindowManager->lastDlg==owner && shaded!=!!bar->IsSet(h3::eControlState::SHADED))
    {bar->Draw();bar->Refresh();}
}
}
