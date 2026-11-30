import json
import os
import datetime

from flask import Flask, jsonify, request
from flask_sqlalchemy import SQLAlchemy
from flask_migrate import Migrate
from sqlalchemy import select

from db_ext import db

app = Flask(__name__)
app.config["SQLALCHEMY_DATABASE_URI"] = os.getenv("DATABASE_URL", "")

db.init_app(app)
migrate = Migrate(app, db)
from models.machine import MachineModel
from models.command import CommandModel

@app.route("/machine", methods=["POST", "GET"])
def add_machine():
    if request.method == "POST":
        if request.is_json:
            data = request.get_json()
            new_machine = MachineModel(state=data["state"], ip=str(request.remote_addr), uuid=data["uuid"])
            db.session.add(new_machine)
            db.session.commit()
            return {"message": f"New machine: {new_machine.ip}"}
        else:
            return {"error": "req not json"}
        
    if request.method == "GET":
        machines = MachineModel.query.all()
        results = [
            {
                "id": machine.id,
                "state": machine.state,
                "ip": machine.ip,
                "uuid": machine.uuid,
            } for machine in machines ]
        return {"count": len(results), "machines": results}


@app.route("/command/<machine_uuid>", methods=["POST", "GET"])
def add_command_to_queue(machine_uuid):
    if request.method == "POST":
        if request.is_json:
            data = request.get_json()
            machine_result = db.session.scalar(select(MachineModel).filter_by(ip=data["ip"]))
            new_command = CommandModel(machine_uuid=machine_result.uuid, command=data["command"])
            db.session.add(new_command);
            db.session.commit()
            return {"message": f"command {new_command.command} to machine {new_command.machine_uuid} in queue"}
        else:
            return {"error": "req is not json"}

    if request.method == "GET":
        machine_result = db.session.scalar(select(MachineModel).filter_by(uuid=machine_uuid))
        commands_result = db.session.scalars(select(CommandModel).filter_by(machine_uuid=machine_result.uuid))
        commands = []
        for command in commands_result:
            commands.append({
                "id": command.id,
                "machine_uuid": command.machine_uuid,
                "command": command.command,
            })
            db.session.delete(command)

        db.session.commit()

        return jsonify(commands)

        
if __name__ == '__main__':
    app.run(debug=True, port=8888, host="0.0.0.0")