#include "ClimbApiLibrary2.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

void UClimbApiLibrary2::SendResult(const FString& Name, int32 Mistakes, int32 Age, const FString& Role)
{
    TSharedRef<FJsonObject> Json = MakeShared<FJsonObject>();
    Json->SetStringField(TEXT("name"), Name);
    Json->SetNumberField(TEXT("mistakes"), Mistakes);
    Json->SetNumberField(TEXT("age"), Age);
    Json->SetStringField(TEXT("role"), Role);

    FString Body;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Body);
    FJsonSerializer::Serialize(Json, Writer);

    TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Req = FHttpModule::Get().CreateRequest();
    Req->SetURL(TEXT("http://localhost:5050/results"));
    Req->SetVerb(TEXT("POST"));
    Req->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
    Req->SetContentAsString(Body);

    Req->OnProcessRequestComplete().BindLambda(
        [](FHttpRequestPtr, FHttpResponsePtr Res, bool bOk)
        {
            if (!bOk || !Res.IsValid())
            {
                UE_LOG(LogTemp, Warning, TEXT("ClimbSafley API not reachable"));
                return;
            }
            UE_LOG(LogTemp, Log, TEXT("API %d: %s"), Res->GetResponseCode(), *Res->GetContentAsString());
        });

    Req->ProcessRequest();
}