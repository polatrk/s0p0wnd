import os
import datetime

from flask import Flask, request
from flask_sqlalchemy import SQLAlchemy
from flask_migrate import Migrate

app = Flask(__name__)
app.config["SQLALCHEMY_DATABASE_URI"] = os.getenv("DATABASE_URL", "")

db = SQLAlchemy(app)
migrate = Migrate(app, db)

class MachineModel(db.Model):
    __tablename__ = "machines"

    id = db.Column(db.Integer, primary_key=True)
    state = db.Column(db.Boolean)
    ip = db.Column(db.String(100))

    def __init__(self, state, ip):
        self.state = state
        self.ip = ip

    def __repr__(self):
        return f"<Machine {self.ip}>"

class CommandModel(db.Model):
    __tablename__ = "machines"

    id = db.Column(db.Integer, primary_key=True)
    machine_id = db.Column(db.Boolean)
    command = db.Column(db.String(100))
    date = db.Column(db.DateTime)

    def __init__(self, machine_id, command, date):
        self.machine_id = machine_id
        self.command = command
        self.date = date

    def __repr__(self):
        return f"<Command {self.command}>"

@app.route("/machine", methods=["POST", "GET"])
def add_machine():
    if request.method == "POST":
        if request.is_json:
            data = request.get_json()
            new_machine = MachineModel(state=data["state"], ip=data["ip"])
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
                "ip": machine.ip
            } for machine in machines ]
        return {"count": len(results), "machines": results}


@app.route("/command", methods=["POST", "GET"])
def add_command_to_queue():
    if request.method == "POST":
        if request.is_json:
            data = request.get_json()
            new_command = CommandModel(machine_id=data["machine_id"], command=data["commande"], date=(datetime.datetime.now()))
            db.session.add(new_command);
            db.session.commit()
            return {"message": f"command {new_command.command} to machine {new_command.machine_id} in queue"}
        else:
            return {"error": "req is not json"}

    if request.method == "GET":
        
if __name__ == '__main__':
    app.run(debug=True, port=8888, host="0.0.0.0")