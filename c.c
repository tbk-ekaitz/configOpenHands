# Variables (Rellénalas primero)
export SERVER_IP="localhost"       # La IP de tu servidor donde corre el Gateway
export MY_TBK_KEY="tbk-65fcdc4e7529c0d93cc27c8d89bd4f05ebc2c356827d8ce2fec2a9c2bdf65f29"      # Tu key del Gateway

docker run -it --pull=always --name openhands-agent \
 -e SANDBOX_USER_ID=$(id -u) \
 -e WORKSPACE_MOUNT_PATH=$PWD/workspace \
 -e DEBUG="false" \
 -e AGENT="CodeActAgent" \
 
 # --- CONEXIÓN AL GATEWAY ---
 -e LLM_BASE_URL="http://$SERVER_IP:8080/v1" \
 -e LLM_API_KEY="$MY_TBK_KEY" \
 
 # --- EL CAMBIO CLAVE ---
 # Mantenemos el prefijo 'openai/' para que OpenHands sepa hablar el protocolo,
 # pero le pedimos el modelo exacto de Nvidia a tu Gateway.
 -e LLM_MODEL="openai/nvidia/nemotron-3-nano-30b-a3b:free" \
 
 -v /var/run/docker.sock:/var/run/docker.sock \
 -v $PWD/workspace:/opt/workspace_base \
 -p 3000:3000 \
 --add-host=host.docker.internal:host-gateway \
 ghcr.io/all-hands-ai/openhands:0.16