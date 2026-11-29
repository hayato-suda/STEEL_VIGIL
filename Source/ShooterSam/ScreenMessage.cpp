// Fill out your copyright notice in the Description page of Project Settings.


#include "ScreenMessage.h"

void UScreenMessage::SetMessageText(FString Message)
{
	FText Text = FText::FromString(Message);//FStringをFTextへ変換
	MessageText->SetText(Text);//バインドしたMesageTextウィジェットにTextをセット
}
