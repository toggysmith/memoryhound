import React from "react";

export default function ButtonComponent({text}) {
    return (
        <div class = "bg-green-400 w-fit py-2 px-4 rounded-lg cursor-pointer">
            <p class = "text-white font-bold select-none">{text}</p>
        </div>
    );
}