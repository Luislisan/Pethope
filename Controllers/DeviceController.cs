using AnimalFeederStream.Services;
using Microsoft.AspNetCore.Mvc;

namespace AnimalFeederStream.Controllers;

[Route("api/[controller]")]
[ApiController]
public class DeviceController : ControllerBase
{
    private readonly FeedService _feedService;
    private readonly ILogger<DeviceController> _logger;

    public DeviceController(FeedService feedService, ILogger<DeviceController> logger)
    {
        _feedService = feedService;
        _logger = logger;
    }

    // GET /api/device/commands
    // ESP32 polls this endpoint
    [HttpGet("commands")]
    public IActionResult GetCommands()
    {
        var command = _feedService.GetNextCommand();
        if (command != null)
        {
            _logger.LogInformation("Device retrieved command: {Command}", command);
            return Ok(new { command = command });
        }
        
        return Ok(new { command = "NONE" });
    }

    // POST /api/device/ack
    // ESP32 sends acknowledgement here
    [HttpPost("ack")]
    public IActionResult Acknowledge([FromBody] DeviceAck ack)
    {
        _logger.LogInformation("Device acknowledged: {Status} - {Message}", ack.Status, ack.Message);
        return Ok();
    }
}

public class DeviceAck
{
    public string Status { get; set; } = "";
    public string Message { get; set; } = "";
}
