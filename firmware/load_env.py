Import("env")

from pathlib import Path


project_root = Path(env.subst("$PROJECT_DIR")).parent
env_file = project_root / ".env"
allowed_values = {
    "WIFI_SSID": "PLANT_CARE_WIFI_SSID",
    "WIFI_PASS": "PLANT_CARE_WIFI_PASS",
    "MQTT_BROKER": "PLANT_CARE_MQTT_BROKER",
}
definitions = []

if env_file.is_file():
    for line_number, raw_line in enumerate(
        env_file.read_text(encoding="utf-8").splitlines(), start=1
    ):
        line = raw_line.strip()
        if not line or line.startswith("#"):
            continue

        key, separator, value = line.partition("=")
        key = key.strip()
        value = value.strip()
        if not separator or (
            key not in allowed_values and key != "MQTT_PORT"
        ):
            raise ValueError(
                f"Unsupported .env key on line {line_number}: {key or '<empty>'}"
            )

        if len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'":
            value = value[1:-1]

        if key == "MQTT_PORT":
            try:
                port = int(value)
            except ValueError as error:
                raise ValueError(
                    f"MQTT_PORT on line {line_number} must be an integer"
                ) from error
            if not 1 <= port <= 65535:
                raise ValueError(
                    f"MQTT_PORT on line {line_number} must be between 1 and 65535"
                )
            definitions.append(("PLANT_CARE_MQTT_PORT", str(port)))
        else:
            encoded = ",".join(str(byte) for byte in value.encode("utf-8") + b"\0")
            definitions.append((allowed_values[key] + "_BYTES", encoded))

if definitions:
    env.Append(CPPDEFINES=definitions)
