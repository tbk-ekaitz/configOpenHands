# Rellena esto antes de ejecutar
export SERVER_IP="192.168.1.XX"       # IP de la máquina con el Gateway
export MY_TBK_KEY="tbk-xxxxxxxx"      # Tu key generada
export WORKSPACE_DIR="./workspace"    # Donde se guardará el código

docker run -it --pull=always --name openhands-agent \
 -e SANDBOX_USER_ID=$(id -u) \
 -e WORKSPACE_MOUNT_PATH=$WORKSPACE_DIR \
 -e LLM_BASE_URL="http://$SERVER_IP:8080/v1" \
 -e LLM_API_KEY="$MY_TBK_KEY" \
 -e LLM_MODEL="openai/anthropic/claude-3.5-sonnet" \
 -e AGENT="CodeActAgent" \
 -v /var/run/docker.sock:/var/run/docker.sock \
 -v $WORKSPACE_DIR:/opt/workspace_base \
 -p 3000:3000 \
 --add-host=host.docker.internal:host-gateway \
 ghcr.io/all-hands-ai/openhands:0.16