// Hint delivery for SAR Limited Lives. Self-contained so the addon does not depend on any other mod.
modded class SCR_PlayerController : PlayerController
{
	// Call from the server. The host's own controller is local; remote players get an owner-only RPC.
	void DXTRLR_ShowHint(string message, string title, float duration)
	{
		if (this == GetGame().GetPlayerController())
			DXTRLR_TryShowHint(message, title, duration, 0);
		else
			Rpc(RpcDo_DXTRLR_ShowHint, message, title, duration);
	}

	//------------------------------------------------------------------------------------------------
	[RplRpc(RplChannel.Reliable, RplRcver.Owner)]
	protected void RpcDo_DXTRLR_ShowHint(string message, string title, float duration)
	{
		DXTRLR_TryShowHint(message, title, duration, 0);
	}

	//------------------------------------------------------------------------------------------------
	// The hint manager may not exist yet right after a spawn or join. Retry for up to 10 seconds.
	protected void DXTRLR_TryShowHint(string message, string title, float duration, int attempt)
	{
		SCR_HintManagerComponent hintMgr = SCR_HintManagerComponent.GetInstance();
		if (hintMgr)
		{
			hintMgr.ShowCustomHint(message, title, duration, false, EFieldManualEntryId.NONE, true);
			return;
		}

		if (attempt < 20)
			GetGame().GetCallqueue().CallLater(DXTRLR_TryShowHint, 500, false, message, title, duration, attempt + 1);
	}
}