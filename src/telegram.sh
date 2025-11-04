TELEGRAM_BOT_TOKEN="7525687416:AAF-B6DdVTRPfc-NVR4myi1xl-yXOF9Go8c"
TELEGRAM_USER_ID="358961776"
API_URL="https://api.telegram.org/bot$TELEGRAM_BOT_TOKEN/sendMessage"

TEXT="CICD stage: $1%0AProject:+$CI_PROJECT_NAME%0ABranch:+$CI_COMMIT_REF_SLUG%0A%0AStatus:+$CI_JOB_STATUS"

curl -s -d "chat_id=$TELEGRAM_USER_ID&disable_web_page_preview=1&text=$TEXT" $API_URL > /dev/null