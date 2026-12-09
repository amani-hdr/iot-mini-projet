
import json
import boto3

iot = boto3.client(
    'iot-data',
    endpoint_url='https://a3jwmvnik235rs-ats.iot.us-east-1.amazonaws.com'
)

cloudwatch = boto3.client('cloudwatch')

THRESHOLD = 30
COMMAND_TOPIC = "group4/garden/command"


def lambda_handler(event, context):

    device_id = event.get("deviceId", "Group4_ESP32")
    moisture = float(event["soilMoisture"])
    valve_status = int(event.get("valveStatus", 0))

    # Automatic watering decision
    if moisture < THRESHOLD:
        command = "open"
    else:
        command = "close"

    # Send MQTT command to ESP32
    iot.publish(
        topic=COMMAND_TOPIC,
        qos=1,
        payload=json.dumps({"valve": command})
    )

    # Send metrics to CloudWatch for Grafana
    cloudwatch.put_metric_data(
        Namespace="Group4/SmartGarden",
        MetricData=[
            {
                "MetricName": "SoilMoisture",
                "Dimensions": [
                    {
                        "Name": "DeviceId",
                        "Value": device_id
                    }
                ],
                "Value": moisture,
                "Unit": "Percent"
            },
            {
                "MetricName": "ValveStatus",
                "Dimensions": [
                    {
                        "Name": "DeviceId",
                        "Value": device_id
                    }
                ],
                "Value": valve_status,
                "Unit": "None"
            }
        ]
    )

    print(f"Soil moisture: {moisture}%")
    print(f"Valve command: {command}")

    return {
        "statusCode": 200,
        "body": json.dumps({
            "soilMoisture": moisture,
            "valveCommand": command
        })
    }
